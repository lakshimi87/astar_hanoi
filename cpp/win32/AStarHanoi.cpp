//-------------------------------------------------------------------
//	File:		AStarHanoi.cpp
//	Author:		Edan Choi
//	Date:		2014.11.25.
//	Contact:	http://sdev.tistory.com
//	Update:
//
//-------------------------------------------------------------------
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <CommCtrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <process.h>

#include "../SolveHanoi.h"
#include "resource.h"

//	Forward function definitions.
LRESULT CALLBACK WinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT OnCreate(HWND hWnd, UINT message, WPARAM wParam);
LRESULT OnTimer(HWND hWnd, UINT message, WPARAM wParam);
LRESULT OnPaint(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
INT_PTR CALLBACK DlgProcInput(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
void Draw(HDC dc);
bool Process();

//	global variables.
HINSTANCE hInst;
HWND hMain = NULL;
HWND hTowers = NULL;
HWND hdisks = NULL;
HWND hMoves = NULL;
HWND hNodes = NULL;
HWND hMethod = NULL;

HanoiParams param = { 3, 5, 0, 0, 0, 0 };
int current = 0;
int x, y;
char disks[10];
int moves = 0;
int phase = 0;
int anim = 0;

#define	BUTTON_RUN				(2001)

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR, int nCmdShow)
{
	hInst = hInstance;

	//	Register window class.
	{
		WNDCLASSEXW wcex;
		wcex.cbSize = sizeof(WNDCLASSEX);

		wcex.style			= CS_HREDRAW | CS_VREDRAW;
		wcex.lpfnWndProc	= WinProc;
		wcex.cbClsExtra		= 0;
		wcex.cbWndExtra		= 0;
		wcex.hInstance		= hInstance;
		wcex.hIcon			= LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MAIN));
		wcex.hCursor		= LoadCursor(NULL, IDC_ARROW);
		wcex.hbrBackground	= (HBRUSH)(COLOR_WINDOW+1);
		wcex.lpszMenuName	= NULL;
		wcex.lpszClassName	= L"AStarHanoi";
		wcex.hIconSm		= LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_MAIN));
		RegisterClassExW(&wcex);
	}

	RECT rt = { 0, 0, 600, 300 };
	AdjustWindowRect(&rt, WS_OVERLAPPEDWINDOW, FALSE);
	hMain = CreateWindowEx( 0L, L"AStarHanoi", L"A* Hanoi", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, rt.right-rt.left, rt.bottom-rt.top, NULL, NULL, hInstance, NULL);
	if( hMain == NULL ) return 1;
	UpdateWindow(hMain);
	ShowWindow(hMain, nCmdShow);

	MSG msg;
	while( GetMessage(&msg, NULL, 0, 0) )
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}

LRESULT CALLBACK WinProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch(message)
	{
		case WM_CREATE:
			return OnCreate(hWnd, message, wParam);

		case WM_COMMAND:
			if(LOWORD(wParam) == IDCANCEL)
			{
				DestroyWindow(hWnd);
			}
			else if(LOWORD(wParam) == BUTTON_RUN && HIWORD(wParam) == BN_CLICKED)
			{
				wchar_t buffer[128];
				SendMessageW(hTowers, WM_GETTEXT, 128, (LPARAM)buffer);
				param.numPegs = _wtoi(buffer);
				SendMessageW(hdisks, WM_GETTEXT, 128, (LPARAM)buffer);
				param.numDisks = _wtoi(buffer);
				param.method = SendMessageW(hMethod, CB_GETCURSEL, 0, 0);
				Process();
			}
			return 0;

		case WM_TIMER:
			return OnTimer(hWnd, message, wParam);

		case WM_PAINT:
			return OnPaint(hWnd, message, wParam, lParam);

		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
	}
	return DefWindowProc(hWnd, message, wParam, lParam);
}

LRESULT OnCreate(HWND hWnd, UINT message, WPARAM wParam)
{
	CreateWindowExW(0L, WC_STATICW, L"# of Pegs", WS_CHILD | WS_VISIBLE, 510, 10, 80, 20, hWnd, NULL, hInst, NULL);
	CreateWindowExW(0L, WC_STATICW, L"# of disks", WS_CHILD | WS_VISIBLE, 510, 50, 80, 20, hWnd, NULL, hInst, NULL);
	hTowers = CreateWindowExW(WS_EX_CLIENTEDGE, WC_EDITW, L"3", WS_CHILD | WS_VISIBLE, 510, 30, 80, 20, hWnd, NULL, hInst, NULL);
	hdisks = CreateWindowExW(WS_EX_CLIENTEDGE, WC_EDITW, L"5", WS_CHILD | WS_VISIBLE, 510, 70, 80, 20, hWnd, NULL, hInst, NULL);
	hMethod = CreateWindowExW(0L, WC_COMBOBOXW, L"", CBS_DROPDOWN | WS_CHILD | WS_VISIBLE, 510, 100, 80, 60, hWnd, NULL, hInst, NULL);

	CreateWindowExW(0L, WC_STATICW, L"Moves:", WS_CHILD | WS_VISIBLE, 510, 170, 80, 20, hWnd, NULL, hInst, NULL);
	hMoves = CreateWindowExW(WS_EX_CLIENTEDGE, WC_STATICW, L"0", WS_CHILD | WS_VISIBLE, 510, 190, 80, 20, hWnd, NULL, hInst, NULL);
	CreateWindowExW(0L, WC_STATICW, L"Nodes:", WS_CHILD | WS_VISIBLE, 510, 220, 80, 20, hWnd, NULL, hInst, NULL);
	hNodes = CreateWindowExW(WS_EX_CLIENTEDGE, WC_STATICW, L"0", WS_CHILD | WS_VISIBLE, 510, 240, 80, 20, hWnd, NULL, hInst, NULL);
	CreateWindowExW(0L, WC_BUTTONW, L"Run!", WS_CHILD | WS_VISIBLE, 510, 270, 80, 20, hWnd, (HMENU)BUTTON_RUN, hInst, NULL);

	SendMessageW(hMethod, CB_ADDSTRING, 0, (LPARAM)L"Simple");
	SendMessageW(hMethod, CB_ADDSTRING, 0, (LPARAM)L"Complex");
	SendMessageW(hMethod, CB_SETCURSEL, 0, 0L);

	SetTimer(hWnd, 1001, 50, NULL);

	return 0;
}

LRESULT OnTimer(HWND hWnd, UINT message, WPARAM wParam)
{
	if( phase == 0 ) return 0;
	if( phase == 1 )
	{
		wchar_t buf[128];
		swprintf(buf, L"%d", param.numNodes);
		SetWindowTextW(hNodes, buf);
		if( param.numResult != 0 ) { phase = 2; return 0; }
	}
	else if( phase == 2 )
	{
		HDC dc = GetDC(hWnd);
		Draw(dc);
		if( param.numResult == 0 ) { phase = 0; return 0; }
		for( int i = 0 ; i < param.numDisks ; i++ )
		{
			if( disks[i] == param.result[param.numResult*2-2] )
			{
				disks[i] = param.result[param.numResult*2-1];
				break;
			}
		}
		param.numResult--;
		moves++;
	}

	return 0;
}

LRESULT OnPaint(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	PAINTSTRUCT ps;
	HDC dc = BeginPaint(hWnd, &ps);
	Draw(dc);
	EndPaint(hWnd, &ps);
	return 0;
}

void Draw(HDC dc)
{
	Rectangle(dc, 0, 0, 500, 300);
	for( int i = 0 ; i < param.numPegs ; i++ )
	{
		Rectangle(dc, 50+i*100-2, 50, 50+i*100+2, 250);
		for( int j = param.numDisks-1, c = 0 ; j >= 0 ; j-- )
		{
			if( disks[j] != i ) continue;
			Rectangle(dc, 50+i*100-10-j*4, 240-c*10, 50+i*100+10+j*4, 250-c*10);
			c++;
		}
	}
	wchar_t buf[128];
	swprintf(buf, L"%d", moves);
	SetWindowTextW(hMoves, buf);
}

bool Process()
{
	_beginthread(SolveHanoi, 0, &param);
	memset(disks, 0, sizeof(disks) );
	phase = 1;
	moves = 0;
	HDC dc = GetDC(hMain);
	Draw(dc);

	return true;
}

