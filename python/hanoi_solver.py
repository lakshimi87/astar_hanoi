#!/usr/bin/env python3
"""
A* algorithm solver for Tower of Hanoi with k pegs.
Port of the C++ implementation by Edan Choi (2014).
"""
import argparse
import heapq


def simple_heuristic(state):
    """Count disks not on goal peg (peg 1)."""
    return sum(1 for p in state if p != 1)


def complex_heuristic(state, num_pegs):
    """Tighter heuristic accounting for intermediate peg usage."""
    n = len(state)
    est = 0
    k = 0
    # Find highest disk not yet on goal
    i = n - 1
    while i >= 0 and state[i] == 1:
        i -= 1
    # Count cost for remaining disks
    while i >= 0:
        est += 2
        k |= 1 << state[i]
        i -= 1
    # Subtract for intermediate pegs already in use
    for p in range(num_pegs):
        if p != 1 and (k & (1 << p)):
            est -= 1
    return est


class HanoiSolver:
    def __init__(self, num_pegs, num_disks, method=0):
        self.num_pegs = num_pegs
        self.num_disks = num_disks
        self.method = method

    def _heuristic(self, state):
        if self.method == 0:
            return simple_heuristic(state)
        else:
            return complex_heuristic(state, self.num_pegs)

    def solve(self):
        initial = tuple([0] * self.num_disks)
        h0 = self._heuristic(initial)

        # g_scores[state] = (g, parent_state, move)
        g_scores = {initial: (0, None, None)}
        counter = 0
        # Priority queue: (f, counter, state)
        open_set = [(h0, counter, initial)]
        num_nodes = 1

        while open_set:
            f, _, current = heapq.heappop(open_set)
            g_current = g_scores[current][0]

            # Skip if we already found a better path
            if g_current + self._heuristic(current) > f:
                continue

            # Goal check
            if self._heuristic(current) == 0:
                # Reconstruct path
                moves = []
                state = current
                while g_scores[state][1] is not None:
                    _, parent, move = g_scores[state]
                    moves.append(move)
                    state = parent
                moves.reverse()
                return moves, num_nodes

            state_list = list(current)

            # Generate successors
            for i in range(self.num_pegs):
                # Find top (smallest) disk on peg i
                top_disk = -1
                for d in range(self.num_disks):
                    if state_list[d] == i:
                        top_disk = d
                        break
                if top_disk < 0:
                    continue

                for j in range(self.num_pegs):
                    if i == j:
                        continue
                    # Check if move is valid (no smaller disk on peg j)
                    valid = True
                    for d in range(top_disk):
                        if state_list[d] == j:
                            valid = False
                            break
                    if not valid:
                        continue

                    # Create new state
                    new_list = state_list.copy()
                    new_list[top_disk] = j
                    new_state = tuple(new_list)
                    new_g = g_current + 1

                    if new_state not in g_scores or new_g < g_scores[new_state][0]:
                        g_scores[new_state] = (new_g, current, (i, j))
                        h = self._heuristic(new_state)
                        counter += 1
                        heapq.heappush(open_set, (new_g + h, counter, new_state))
                        if new_state not in g_scores or len(g_scores) > num_nodes:
                            num_nodes = len(g_scores)
                        num_nodes = len(g_scores)

        return [], num_nodes  # No solution found


def run_gui(num_pegs, num_disks, method, moves, num_nodes):
    """Pygame visualization of the Hanoi solution."""
    import pygame

    # Layout constants
    PEG_SPACING = 100
    MARGIN_LEFT = 60
    MARGIN_TOP = 80
    FLOOR_Y = 280
    PEG_HEIGHT = 200
    DISK_HEIGHT = 16
    MIN_DISK_WIDTH = 20
    DISK_WIDTH_STEP = 12
    WIN_WIDTH = max(MARGIN_LEFT * 2 + PEG_SPACING * (num_pegs - 1), 400)
    WIN_HEIGHT = 360

    # Colors
    BG_COLOR = (30, 30, 40)
    PEG_COLOR = (140, 140, 140)
    FLOOR_COLOR = (100, 100, 100)
    TEXT_COLOR = (220, 220, 220)
    LABEL_COLOR = (160, 160, 180)
    BUTTON_COLOR = (60, 80, 120)
    BUTTON_HOVER = (80, 100, 150)
    BUTTON_TEXT = (220, 220, 240)

    # Disk colors (cycle through a palette)
    DISK_PALETTE = [
        (220, 80, 80), (80, 180, 80), (80, 120, 220),
        (220, 180, 50), (180, 80, 220), (80, 200, 200),
        (220, 130, 60), (160, 220, 80), (220, 80, 180),
        (100, 160, 60), (60, 140, 180), (200, 200, 80),
        (180, 100, 140), (100, 200, 140), (140, 100, 200),
        (200, 140, 100), (100, 180, 200), (200, 100, 200),
        (140, 200, 100), (200, 160, 200),
    ]

    pygame.init()
    screen = pygame.display.set_mode((WIN_WIDTH, WIN_HEIGHT))
    pygame.display.set_caption("A* Hanoi")
    font = pygame.font.SysFont(None, 24)
    small_font = pygame.font.SysFont(None, 20)
    clock = pygame.time.Clock()

    # State: disks[i] = peg number for disk i (0=smallest)
    disks = [0] * num_disks
    move_index = 0
    playing = False
    speed = 5  # moves per second

    def peg_x(p):
        return MARGIN_LEFT + p * PEG_SPACING

    def draw():
        screen.fill(BG_COLOR)

        # Floor
        pygame.draw.line(screen, FLOOR_COLOR,
                         (MARGIN_LEFT - 40, FLOOR_Y),
                         (peg_x(num_pegs - 1) + 40, FLOOR_Y), 2)

        # Pegs
        for p in range(num_pegs):
            px = peg_x(p)
            pygame.draw.rect(screen, PEG_COLOR,
                             (px - 2, FLOOR_Y - PEG_HEIGHT, 4, PEG_HEIGHT))
            # Peg label
            label = small_font.render(str(p), True, LABEL_COLOR)
            screen.blit(label, (px - label.get_width() // 2, FLOOR_Y + 4))

        # Disks on each peg
        for p in range(num_pegs):
            px = peg_x(p)
            slot = 0
            for d in range(num_disks - 1, -1, -1):  # largest first
                if disks[d] != p:
                    continue
                w = MIN_DISK_WIDTH + d * DISK_WIDTH_STEP
                h = DISK_HEIGHT
                x = px - w // 2
                y = FLOOR_Y - (slot + 1) * h
                color = DISK_PALETTE[d % len(DISK_PALETTE)]
                pygame.draw.rect(screen, color, (x, y, w, h), border_radius=3)
                # Disk number
                num_label = small_font.render(str(d), True, (255, 255, 255))
                screen.blit(num_label, (px - num_label.get_width() // 2,
                                        y + (h - num_label.get_height()) // 2))
                slot += 1

        # Info text
        info_y = 10
        title = font.render(
            f"A* Hanoi: {num_disks} disks, {num_pegs} pegs, "
            f"{'simple' if method == 0 else 'complex'}", True, TEXT_COLOR)
        screen.blit(title, (10, info_y))

        step_text = font.render(
            f"Step: {move_index}/{len(moves)}   Nodes: {num_nodes}",
            True, TEXT_COLOR)
        screen.blit(step_text, (10, info_y + 28))

        if move_index > 0:
            src, dst = moves[move_index - 1]
            move_text = small_font.render(
                f"Last: Peg {src} -> Peg {dst}", True, LABEL_COLOR)
            screen.blit(move_text, (10, info_y + 52))

        # Buttons
        btn_y = WIN_HEIGHT - 40
        buttons = []

        # Play/Pause
        play_label = "Pause" if playing else "Play"
        btn_play = pygame.Rect(10, btn_y, 60, 30)
        buttons.append(("play", btn_play, play_label))

        # Step
        btn_step = pygame.Rect(80, btn_y, 60, 30)
        buttons.append(("step", btn_step, "Step"))

        # Reset
        btn_reset = pygame.Rect(150, btn_y, 60, 30)
        buttons.append(("reset", btn_reset, "Reset"))

        # Speed
        speed_text = small_font.render(f"Speed: {speed}/s", True, LABEL_COLOR)
        screen.blit(speed_text, (230, btn_y + 6))

        # +/- speed buttons
        btn_slower = pygame.Rect(330, btn_y, 30, 30)
        buttons.append(("slower", btn_slower, "-"))
        btn_faster = pygame.Rect(365, btn_y, 30, 30)
        buttons.append(("faster", btn_faster, "+"))

        mx, my = pygame.mouse.get_pos()
        for _, rect, label in buttons:
            hover = rect.collidepoint(mx, my)
            pygame.draw.rect(screen, BUTTON_HOVER if hover else BUTTON_COLOR,
                             rect, border_radius=4)
            txt = small_font.render(label, True, BUTTON_TEXT)
            screen.blit(txt, (rect.x + (rect.w - txt.get_width()) // 2,
                              rect.y + (rect.h - txt.get_height()) // 2))

        pygame.display.flip()
        return buttons

    # Timer for auto-play
    MOVE_EVENT = pygame.USEREVENT + 1
    timer_set = False

    def update_timer():
        nonlocal timer_set
        if playing and speed > 0:
            pygame.time.set_timer(MOVE_EVENT, max(1000 // speed, 10))
            timer_set = True
        else:
            pygame.time.set_timer(MOVE_EVENT, 0)
            timer_set = False

    def do_step():
        nonlocal move_index
        if move_index < len(moves):
            src, dst = moves[move_index]
            # Find top disk on source peg
            for d in range(num_disks):
                if disks[d] == src:
                    disks[d] = dst
                    break
            move_index += 1

    def do_reset():
        nonlocal move_index, playing
        for i in range(num_disks):
            disks[i] = 0
        move_index = 0
        playing = False
        update_timer()

    running = True
    while running:
        buttons = draw()
        clock.tick(60)

        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            elif event.type == pygame.KEYDOWN:
                if event.key == pygame.K_ESCAPE or event.key == pygame.K_q:
                    running = False
                elif event.key == pygame.K_SPACE:
                    if move_index >= len(moves):
                        do_reset()
                    playing = not playing
                    update_timer()
                elif event.key == pygame.K_RIGHT:
                    do_step()
                elif event.key == pygame.K_r:
                    do_reset()
                elif event.key == pygame.K_UP:
                    speed = min(speed + 1, 30)
                    update_timer()
                elif event.key == pygame.K_DOWN:
                    speed = max(speed - 1, 1)
                    update_timer()
            elif event.type == MOVE_EVENT:
                if playing:
                    do_step()
                    if move_index >= len(moves):
                        playing = False
                        update_timer()
            elif event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
                mx, my = event.pos
                for name, rect, _ in buttons:
                    if rect.collidepoint(mx, my):
                        if name == "play":
                            if move_index >= len(moves):
                                do_reset()
                            playing = not playing
                            update_timer()
                        elif name == "step":
                            playing = False
                            update_timer()
                            do_step()
                        elif name == "reset":
                            do_reset()
                        elif name == "slower":
                            speed = max(speed - 1, 1)
                            update_timer()
                        elif name == "faster":
                            speed = min(speed + 1, 30)
                            update_timer()

    pygame.quit()


def main():
    parser = argparse.ArgumentParser(description="A* Tower of Hanoi Solver")
    parser.add_argument("--pegs", type=int, default=3, help="Number of pegs (default: 3)")
    parser.add_argument("--disks", type=int, default=5, help="Number of disks (default: 5)")
    parser.add_argument("--method", choices=["simple", "complex"], default="simple",
                        help="Heuristic method (default: simple)")
    parser.add_argument("--no-gui", action="store_true", help="CLI only, no pygame window")
    args = parser.parse_args()

    if args.pegs < 3:
        print("Error: pegs must be >= 3")
        return 1
    if args.disks < 1:
        print("Error: disks must be >= 1")
        return 1

    method = 0 if args.method == "simple" else 1
    print(f"Solving Tower of Hanoi: {args.disks} disks, {args.pegs} pegs, method={args.method}")

    solver = HanoiSolver(args.pegs, args.disks, method)
    moves, num_nodes = solver.solve()

    print(f"Solution found: {len(moves)} moves, {num_nodes} nodes explored")

    if args.no_gui:
        for i, (src, dst) in enumerate(moves, 1):
            print(f"Step {i}: Peg {src} -> Peg {dst}")
    else:
        run_gui(args.pegs, args.disks, method, moves, num_nodes)

    return 0


if __name__ == "__main__":
    exit(main())
