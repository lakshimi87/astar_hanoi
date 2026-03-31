#!/bin/bash
DIR="$(dirname "$0")"
if [ "$1" = "python" ]; then
    shift
    python3 "$DIR/python/hanoi_solver.py" "$@"
else
    "$DIR/cpp/build/hanoi_cli" "$@"
fi
