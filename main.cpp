#if defined(UNICODE) && !defined(_UNICODE)
    #define _UNICODE
#elif defined(_UNICODE) && !defined(UNICODE)
    #define UNICODE
#endif

#include <tchar.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <vector>
#include "resource.h"
#include "sqlite3.h"
#include "user.h"
#include "globals.h"
#include "tile.h"
#include "level.h"
#include "character.h"
#include "defines.h"

LRESULT CALLBACK WindowProcedure (HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK LoginWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK SignupWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK LevelWindowProcedure (HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK PauseWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FinishWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FinalFinishWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK LeaderboardWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);


HBITMAP initialImage, registerImage, selectLevelImage;

bool continueClicked = false, registered = false;
bool openGateTimerActive = false, closeGateTimerActive = false, speedTimerActive = false, timeTimerActive = false,
    music = true, pause = false;
HWND hwndsignupUsername, hwndsignupPassword, hwndsignupConfirm, hwndloginUsername, hwndloginPassword;
HWND hLogin, hSignup, hPause, hFinish, hLeaderboard;

User* user = nullptr;
Level level;
Tile* gate = NULL;
Tile* powerup = NULL;

unsigned int speed_left = 5, time_left = 5;


TCHAR szClassName[ ] = _T("CodeBlocksWindowsApp");

int WINAPI WinMain (HINSTANCE hThisInstance,
                     HINSTANCE hPrevInstance,
                     LPSTR lpszArgument,
                     int nCmdShow)
{
    HWND hwnd;               /* This is the handle for our window */
    MSG messages;            /* Here messages to the application are saved */
    WNDCLASSEX wincl;        /* Data structure for the windowclass */

    /* The Window structure */
    wincl.hInstance = hThisInstance;
    wincl.lpszClassName = szClassName;
    wincl.lpfnWndProc = WindowProcedure;      /* This function is called by windows */
    wincl.style = CS_DBLCLKS;                 /* Catch double-clicks */
    wincl.cbSize = sizeof (WNDCLASSEX);

    /* Use default icon and mouse-pointer */
    wincl.hIcon = LoadIcon (hThisInstance, MAKEINTRESOURCE(IDI_ICON));
    wincl.hIconSm = LoadIcon (hThisInstance, MAKEINTRESOURCE(IDI_ICON));
    wincl.hCursor = LoadCursor (NULL, IDC_ARROW);
    wincl.lpszMenuName = NULL;                 /* No menu */
    wincl.cbClsExtra = 0;                      /* No extra bytes after the window class */
    wincl.cbWndExtra = 0;                      /* structure or the window instance */
    /* Use Windows's default colour as the background of the window */
    wincl.hbrBackground = (HBRUSH) COLOR_BACKGROUND;

    /* Register the window class, and if it fails quit the program */
    if (!RegisterClassEx (&wincl))
        return 0;

    /* The class is registered, let's create the program*/
    hwnd = CreateWindowEx (
           0,                   /* Extended possibilites for variation */
           szClassName,         /* Classname */
           _T("Shape Escape"),       /* Title Text */
           WS_OVERLAPPEDWINDOW, /* default window */
           100,       /* Windows decides the position */
           100,       /* where the window ends up on the screen */
           1488,                 /* The programs width */
           674,                 /* and height in pixels */
           HWND_DESKTOP,        /* The window is a child-window to desktop */
           NULL,                /* No menu */
           hThisInstance,       /* Program Instance handler */
           NULL                 /* No Window Creation data */
           );

    ShowWindow (hwnd, nCmdShow);

    while (GetMessage (&messages, NULL, 0, 0))
    {
        TranslateMessage(&messages);
        DispatchMessage(&messages);
    }

    return messages.wParam;
}

LRESULT CALLBACK WindowProcedure (HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    RECT rect;
    HDC hdc;
    PAINTSTRUCT ps;
    if (level.getLevel() > 0) {
        Character& character = level.getCharacter();
        Tile t = level.getTile(character.Y, character.X);
    }
    int mouseX, mouseY;
    switch (message)                  /* handle the messages */
    {
        case WM_CREATE: {
            RECT rect;
            GetClientRect(hwnd, &rect);
            user = new User("", "");
            user->initializeImages();
            InvalidateRect(hwnd, &rect, NULL);
            break;
        }
        case WM_PAINT: {
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);

            if (!continueClicked) {
                user->displayInitialImage(hwnd);
            }
            else if (continueClicked && !registered) {
                user->displayRegisterImage(hwnd);
            }
            else if (user != nullptr && user->getLoggedStatus()) {
                if (level.getLevel() > 0) {
                    level.drawLevel(hdc, &rect);
                } else {
                     switch (user->getMaxLevel()) {
                        case 1: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel1.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 2: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel2.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 3: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel3.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 4: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel4.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 5: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel5.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                    }
                    user->displaySelectLevelImage(hwnd);
                }
            }

            EndPaint(hwnd, &ps);
            break;
        }
        case WM_KEYDOWN:
            if(level.getLevel() > 0) {
                Character& character = level.getCharacter();
                Tile t = level.getTile(character.Y, character.X);
                if(!pause){
                    switch(wParam){
                        case VK_UP:
                            GetClientRect(hwnd, &rect);
                            t = level.getTile((character.Y - character.sizeY / 3 - character.dY) / 64, character.X / 64);
                            level.moveUp(gate, rect, hwnd);
                            break;
                        case VK_DOWN:
                            GetClientRect(hwnd, &rect);
                            t = level.getTile((character.Y  + character.sizeY / 3 + character.dY) / 64, character.X / 64);
                            level.moveDown(gate, rect, hwnd);
                            break;
                        case VK_RIGHT:
                            GetClientRect(hwnd, &rect);
                            t = level.getTile(character.Y / 64, (character.X + character.sizeX / 3 + character.dX)/ 64);
                            level.moveRight(gate, rect, hwnd);
                            break;
                        case VK_LEFT:
                            GetClientRect(hwnd, &rect);
                            t = level.getTile(character.Y / 64, (character.X - character.sizeX / 3 - character.dX) / 64);
                            level.moveLeft(gate, rect, hwnd);
                            break;
                    }
                    hdc = GetDC(hwnd);
                    GetClientRect(hwnd, &rect);
                    level.drawLevel(hdc, &rect);
                    ReleaseDC(hwnd, hdc);
                    if(t.tile == Speed){
                        if(speedTimerActive){
                            KillTimer(hwnd, SPEED_TIMER);
                            speed_left = 5;
                        }
                        SetTimer(hwnd, SPEED_TIMER, 1000, NULL);
                        speedTimerActive = true;
                        character.dX = character.dY = 15;
                        level.removePowerUp(character.Y / 64, character.X / 64);
                        powerup = NULL;

                        hdc = GetDC(hwnd);
                        GetClientRect(hwnd, &rect);
                        level.drawLevel(hdc, &rect);
                        ReleaseDC(hwnd, hdc);
                    }
                    else if(t.tile == Time){
                        if(timeTimerActive){
                            KillTimer(hwnd, TIME_TIMER);
                            time_left = 5;
                        }

                        SetTimer(hwnd, TIME_TIMER, 1000, NULL);
                        timeTimerActive = true;
                        level.removePowerUp(character.Y / 64, character.X / 64);
                        powerup = NULL;

                        hdc = GetDC(hwnd);
                        GetClientRect(hwnd, &rect);
                        level.drawLevel(hdc, &rect);
                        ReleaseDC(hwnd, hdc);
                    }
                    else{
                        if(level.getTile((character.Y + character.dY - 32) / 64, (character.X + character.dX - 32) / 64).tile == Finish){
                            GetClientRect(hwnd, &rect);
                                    WNDCLASS wc = {0};
                                    if(level.getLevel() == 5) {
                                        wc.lpfnWndProc = FinalFinishWndProc;
                                    }
                                    else {
                                        wc.lpfnWndProc = FinishWndProc;
                                    }
                                    wc.lpfnWndProc = level.getLevel() == 5 ? FinalFinishWndProc : FinishWndProc;
                                    wc.hInstance = GetModuleHandle(NULL);
                                    wc.lpszClassName = "FinishClass";
                                    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
                                    UnregisterClass("FinishClass", GetModuleHandle(NULL));
                                    RegisterClass(&wc);
                                    hFinish = CreateWindowEx(WS_EX_TOPMOST, "FinishClass", "Finish Window",
                                                            WS_POPUP | WS_BORDER | WS_SYSMENU,
                                                            rect.right / 2 - 75, rect.bottom / 2 - 50, 300, 200,
                                                            hwnd, NULL, GetModuleHandle(NULL), NULL);

                                    ShowWindow(hFinish, SW_SHOW);
                                    pause = !pause;
                        }
                    }
                }
            }
            break;
        case WM_TIMER:
            if(!pause){
                hdc = GetDC(hwnd);
                level.timersHandler(hwnd, hdc, &rect, wParam);
                ReleaseDC(hwnd, hdc);
            }
            break;
        case WM_LBUTTONDOWN: {
            RECT rect;
            GetClientRect(hwnd, &rect);
            if(!continueClicked) {
                if(LOWORD(lParam) >= 1167 && LOWORD(lParam) <= 1167 + 294 && HIWORD(lParam) >= 578 && HIWORD(lParam) <= 578 + 38) {
                    continueClicked = true;
                    InvalidateRect(hwnd, &rect, NULL);
                }
                else if(LOWORD(lParam) >= 1311 && LOWORD(lParam) <= 1364 && HIWORD(lParam) >= 23 && HIWORD(lParam) <= 74) {
                    GetClientRect(hwnd, &rect);

                    WNDCLASS wc = {0};
                    wc.lpfnWndProc = LeaderboardWndProc;
                    wc.hInstance = GetModuleHandle(NULL);
                    wc.lpszClassName = "LeaderboardClass";
                    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

                    UnregisterClass("LeaderboardClass", GetModuleHandle(NULL));
                    RegisterClass(&wc);

                    hLeaderboard = CreateWindowEx(WS_EX_TOPMOST, "LeaderboardClass", "Leaderboard",
                                                  WS_POPUP | WS_BORDER | WS_SYSMENU,
                                                  rect.right / 2 - 50, rect.bottom / 2 - 150, 400, 550,
                                                  hwnd, NULL, GetModuleHandle(NULL), NULL);

                    if (hLeaderboard == NULL) {
                        MessageBox(hwnd, "Failed to create leaderboard window.", "Error", MB_ICONERROR);
                        break;
                    }

                    ShowWindow(hLeaderboard, SW_SHOW);
                    UpdateWindow(hLeaderboard);
                }
                //else if(LOWORD(lParam) >= 1391 && LOWORD(lParam) <= 1311 + 53 && HIWORD(lParam) >= 23 && HIWORD(lParam) <= 23 + 51) {
                    //music
                //}
            }
            else if(continueClicked && !registered) {
                if(LOWORD(lParam) >= 468 && LOWORD(lParam) <= 468 + 247 && HIWORD(lParam) >= 294 && HIWORD(lParam) <= 294 + 39) {
                    registered = true;
                    GetClientRect(hwnd, &rect);
                    WNDCLASS wc = {0};
                    wc.lpfnWndProc = LoginWndProc;
                    wc.hInstance = GetModuleHandle(NULL);
                    wc.lpszClassName = "LoginClass";
                    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

                    RegisterClass(&wc);
                    hLogin = CreateWindowEx(WS_EX_TOPMOST, "LoginClass", "Login Window",
                                            WS_POPUP | WS_BORDER | WS_SYSMENU,
                                            rect.right / 2 - 50, rect.bottom / 2 - 50, 300, 450,
                                            hwnd, NULL, GetModuleHandle(NULL), NULL);

                    ShowWindow(hLogin, SW_SHOW);
                }
                else if(LOWORD(lParam) >= 783 && LOWORD(lParam) <= 783 + 247 && HIWORD(lParam) >= 294 && HIWORD(lParam) <= 294 + 39) {
                    registered = true;
                    GetClientRect(hwnd, &rect);
                    WNDCLASS wc = {0};
                    wc.lpfnWndProc = SignupWndProc;
                    wc.hInstance = GetModuleHandle(NULL);
                    wc.lpszClassName = "SignupClass";
                    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

                    RegisterClass(&wc);
                    hSignup = CreateWindowEx(WS_EX_TOPMOST, "SignupClass", "Signup Window",
                                            WS_POPUP | WS_BORDER | WS_SYSMENU,
                                            rect.right / 2 - 50, rect.bottom / 2 - 50, 300, 450,
                                            hwnd, NULL, GetModuleHandle(NULL), NULL);

                    ShowWindow(hSignup, SW_SHOW);
                }
                else if(LOWORD(lParam) >= 39 && LOWORD(lParam) <= 39 + 115 && HIWORD(lParam) >= 588 && HIWORD(lParam) <= 588 + 33) {
                    continueClicked = false;
                    InvalidateRect(hwnd, &rect, NULL);
                }
                //else if(LOWORD(lParam) >= 1391 && LOWORD(lParam) <= 1311 + 51 && HIWORD(lParam) >= 23 && HIWORD(lParam) <= 23 + 51) {
                    //music
                //}
            }
            else if(user != nullptr && user->getLoggedStatus()) {
                int maxLevel = user->getMaxLevel();
                int selectedLevel = 0;

                if(maxLevel >= 1 && LOWORD(lParam) >= 628 && LOWORD(lParam) <= 628 + 235 && HIWORD(lParam) >= 214 && HIWORD(lParam) <= 214 + 38)
                    selectedLevel = 1;
                else if(maxLevel >= 2 && LOWORD(lParam) >= 628 && LOWORD(lParam) <= 628 + 235 && HIWORD(lParam) >= 280 && HIWORD(lParam) <= 280 + 38)
                    selectedLevel = 2;
                else if(maxLevel >= 3 && LOWORD(lParam) >= 628 && LOWORD(lParam) <= 628 + 235 && HIWORD(lParam) >= 347 && HIWORD(lParam) <= 347 + 38)
                    selectedLevel = 3;
                else if(maxLevel >= 4 && LOWORD(lParam) >= 628 && LOWORD(lParam) <= 628 + 235 && HIWORD(lParam) >= 412 && HIWORD(lParam) <= 412 + 38)
                    selectedLevel = 4;
                else if(maxLevel >= 5 && LOWORD(lParam) >= 628 && LOWORD(lParam) <= 628 + 235 && HIWORD(lParam) >= 479 && HIWORD(lParam) <= 479 + 38)
                    selectedLevel = 5;
                //else if(LOWORD(lParam) >= 1391 && LOWORD(lParam) <= 1311 + 53 && HIWORD(lParam) >= 23 && HIWORD(lParam) <= 23 + 51) {
                    //music
                //}

                if (selectedLevel > 0) {
                    std::srand(std::time(0));
                    level = Level(selectedLevel);
                    level.getCharacter().loadCharacter();

                    SetTimer(hwnd, RANDOM_TIMER, 10000, NULL);
                    SetTimer(hwnd, POWERUP_TIMER, 200, NULL);
                    SetTimer(hwnd, SCORE_TIMER, 1000, NULL);

                    InvalidateRect(hwnd, NULL, TRUE);
                }
            }
            if(level.getLevel() > 0) {
                if(!pause){
                    mouseX = LOWORD(lParam);
                    mouseY = HIWORD(lParam);

                    if(mouseX >= 1305 && mouseX <= 1455){
                        if(mouseY >= 313 && mouseY <= 352){
                            music = !music;
                        }
                        if(mouseY >= 379 && mouseY <= 418){
                                GetClientRect(hwnd, &rect);
                                WNDCLASS wc = {0};
                                wc.lpfnWndProc = PauseWndProc;
                                wc.hInstance = GetModuleHandle(NULL);
                                wc.lpszClassName = "PauseClass";
                                wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);

                                RegisterClass(&wc);
                                hPause = CreateWindowEx(WS_EX_TOPMOST, "PauseClass", "Pause Window",
                                                        WS_POPUP | WS_BORDER | WS_SYSMENU,
                                                        rect.right / 2 - 75, rect.bottom / 2 - 50, 300, 200,
                                                        hwnd, NULL, GetModuleHandle(NULL), NULL);

                                ShowWindow(hPause, SW_SHOW);
                                pause = !pause;
                        }
                        if(mouseY >= 444 && mouseY <= 485){
                            user->updateCredentials("", "", 0, -1, -1, -1, -1);
                            user->setLoggedStatus(false);
                            continueClicked = false;
                            registered = false;
                            pause = false;
                            KillTimer(hwnd, RANDOM_TIMER);
                            KillTimer(hwnd, POWERUP_TIMER);
                            KillTimer(hwnd, SCORE_TIMER);
                            level = Level(0);
                            InvalidateRect(hwnd, NULL, TRUE);
                            UpdateWindow(hwnd);
                        }
                    }
                }
            }
            break;
        }
        case WM_DESTROY: {
            delete user;
            PostQuitMessage (0);       /* send a WM_QUIT to the message queue */
            break;
        }
        default:                      /* for messages that we don't deal with */
            return DefWindowProc (hwnd, message, wParam, lParam);
    }

    return 0;
}

LRESULT CALLBACK LoginWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    HDC hdc, hdcMem, hdcBuffer;
    PAINTSTRUCT ps;
    RECT rect;
    HBITMAP hbmBg, hbmOldBuffer, hbmOld, hbmBuffer;
    int mouseX, mouseY;

    switch (message) {
        case WM_CREATE:
            hwndloginUsername = CreateWindowEx(
                0, "EDIT", "",
                WS_CHILD | WS_VISIBLE | ES_CENTER,
                35, 165, 230, 20,
                hwnd, (HMENU)HWNDLOGINNAME, GetModuleHandle(NULL), NULL);
            hwndloginPassword = CreateWindowEx(
                0, "EDIT", "",
                WS_CHILD | WS_VISIBLE | ES_CENTER | ES_PASSWORD,
                35, 295, 230, 20,
                hwnd, (HMENU)HWNDLOGINPASS, GetModuleHandle(NULL), NULL);
            break;
        case WM_PAINT:
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);
            hbmBg = (HBITMAP) LoadImage(NULL, "slike/login_popup.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

            hdcBuffer = CreateCompatibleDC(hdc);
            hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
            hbmOldBuffer = (HBITMAP)SelectObject(hdcBuffer, hbmBuffer);

            if (hbmBg) {
                 hdcMem = CreateCompatibleDC(hdc);
                 hbmOld = (HBITMAP)SelectObject(hdcMem, hbmBg);

                BitBlt(hdcBuffer, 0, 0, rect.right, rect.bottom, hdcMem, 0, 0, SRCCOPY);

                SelectObject(hdcMem, hbmOld);
                DeleteDC(hdcMem);
            }

            BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);

            SelectObject(hdcBuffer, hbmOldBuffer);
            DeleteObject(hbmBuffer);
            DeleteDC(hdcBuffer);
            DeleteObject(hbmBg);

            EndPaint(hwnd, &ps);
            break;
        case WM_LBUTTONDOWN:
            if(LOWORD(lParam) >= 76 && LOWORD(lParam) <= 76 + 149 && HIWORD(lParam) >= 384 && HIWORD(lParam) <= 384 + 47)
                user->readLoginInput(hwnd);
            break;
        default:
            return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}

LRESULT CALLBACK SignupWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    HDC hdc, hdcMem, hdcBuffer;
    PAINTSTRUCT ps;
    RECT rect;
    HBITMAP hbmBg, hbmOldBuffer, hbmOld, hbmBuffer;
    int mouseX, mouseY;

    switch (message) {
        case WM_CREATE:
            hwndsignupUsername = CreateWindowEx(
                0, "EDIT", "",
                WS_CHILD | WS_VISIBLE | ES_CENTER,
                35, 140, 230, 20,
                hwnd, (HMENU)HWNDSIGNUPNAME, GetModuleHandle(NULL), NULL);
            hwndsignupPassword = CreateWindowEx(
                0, "EDIT", "",
                WS_CHILD | WS_VISIBLE | ES_CENTER | ES_PASSWORD,
                35, 240, 230, 20,
                hwnd, (HMENU)HWNDSIGNUPPASS, GetModuleHandle(NULL), NULL);

            hwndsignupConfirm = CreateWindowEx(
                0, "EDIT", "",
                WS_CHILD | WS_VISIBLE | ES_CENTER | ES_PASSWORD,
                35, 340, 230, 20,
                hwnd, (HMENU)HWNDSIGNUPPASS, GetModuleHandle(NULL), NULL);
            break;
        case WM_PAINT:
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);
            hbmBg = (HBITMAP) LoadImage(NULL, "slike/signup_popup.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

            hdcBuffer = CreateCompatibleDC(hdc);
            hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
            hbmOldBuffer = (HBITMAP)SelectObject(hdcBuffer, hbmBuffer);

            if (hbmBg) {
                 hdcMem = CreateCompatibleDC(hdc);
                 hbmOld = (HBITMAP)SelectObject(hdcMem, hbmBg);

                BitBlt(hdcBuffer, 0, 0, rect.right, rect.bottom, hdcMem, 0, 0, SRCCOPY);

                SelectObject(hdcMem, hbmOld);
                DeleteDC(hdcMem);
            }

            BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);

            SelectObject(hdcBuffer, hbmOldBuffer);
            DeleteObject(hbmBuffer);
            DeleteDC(hdcBuffer);
            DeleteObject(hbmBg);

            EndPaint(hwnd, &ps);
            break;
        case WM_LBUTTONDOWN:
            if(LOWORD(lParam) >= 76 && LOWORD(lParam) <= 76 + 149 && HIWORD(lParam) >= 384 && HIWORD(lParam) <= 384 + 47)
                user->readSignupInput(hwnd);
            break;
        default:
            return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}


LRESULT CALLBACK PauseWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    HDC hdc, hdcMem, hdcBuffer;
    PAINTSTRUCT ps;
    RECT rect;
    HBITMAP hbmPause, hbmOldBuffer, hbmOld, hbmBuffer;
    int mouseX, mouseY;

    switch (message) {
        case WM_PAINT:
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);
            hbmPause = (HBITMAP) LoadImage(NULL, "slike/popup.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

            hdcBuffer = CreateCompatibleDC(hdc);
            hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
            hbmOldBuffer = (HBITMAP)SelectObject(hdcBuffer, hbmBuffer);

            if (hbmPause) {
                 hdcMem = CreateCompatibleDC(hdc);
                 hbmOld = (HBITMAP)SelectObject(hdcMem, hbmPause);

                BitBlt(hdcBuffer, 0, 0, rect.right, rect.bottom, hdcMem, 0, 0, SRCCOPY);

                SelectObject(hdcMem, hbmOld);
                DeleteDC(hdcMem);
            }

            BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);

            SelectObject(hdcBuffer, hbmOldBuffer);
            DeleteObject(hbmBuffer);
            DeleteDC(hdcBuffer);
            DeleteObject(hbmPause);

            EndPaint(hwnd, &ps);
            break;
        case WM_LBUTTONUP:
            mouseX = LOWORD(lParam);
            mouseY = HIWORD(lParam);
            if(mouseX >= 44 && mouseX <= 256){
                if(mouseY >= 24 && mouseY <= 50){
                    pause = !pause;
                    DestroyWindow(hwnd);
                }
                else if(mouseY >= 84 && mouseY <= 113){
                    if(powerup)
                        powerup = NULL;
                    if(gate)
                        gate = NULL;

                    speedTimerActive = speedTimerActive ? !speedTimerActive : speedTimerActive;
                    timeTimerActive = timeTimerActive ? !timeTimerActive : timeTimerActive;
                    openGateTimerActive = openGateTimerActive ? !openGateTimerActive : openGateTimerActive;
                    closeGateTimerActive = closeGateTimerActive ? !closeGateTimerActive : closeGateTimerActive;

                    level.retry();
                    pause = !pause;
                    DestroyWindow(hwnd);
                }
                else if(mouseY >= 145 || mouseY <= 174){
                    pause = false;
                    KillTimer(GetParent(hwnd), RANDOM_TIMER);
                    KillTimer(GetParent(hwnd), POWERUP_TIMER);
                    KillTimer(GetParent(hwnd), SCORE_TIMER);
                    level = Level(0);
                    InvalidateRect(GetParent(hwnd), NULL, TRUE);
                    UpdateWindow(GetParent(hwnd));
                    DestroyWindow(hwnd);
                }
            }
            break;
        default:
            return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}

LRESULT CALLBACK FinishWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    HDC hdc, hdcMem, hdcBuffer;
    PAINTSTRUCT ps;
    RECT rect;
    HBITMAP hbmFinish, hbmOldBuffer, hbmOld, hbmBuffer;
    int mouseX, mouseY;
    static HFONT hFont;
    LOGFONT logFont = {0};
    const TCHAR* fontName = _T("Comic Sans MS");

    switch (message) {
        case WM_CREATE:
            if(level.getLevel() == 5)
            hdc = GetDC(hwnd);
            logFont.lfHeight = -MulDiv(15, GetDeviceCaps(hdc, LOGPIXELSY), 72);
            logFont.lfWeight = FW_SEMIBOLD;
            _tcscpy(logFont.lfFaceName, fontName);

            hFont = CreateFontIndirect(&logFont);
            ReleaseDC(hwnd, hdc);

            if (user != nullptr) {
                int levelNumber = level.getLevel();
                int score = level.getScore();
                user->setLevelScore(levelNumber, score);
                user->saveScore(hwnd, levelNumber, score);
            }

            break;
        case WM_PAINT:
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);
            hbmFinish = (HBITMAP) LoadImage(NULL, "slike/finish.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

            hdcBuffer = CreateCompatibleDC(hdc);
            hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
            hbmOldBuffer = (HBITMAP)SelectObject(hdcBuffer, hbmBuffer);

            if (hbmFinish) {
                 hdcMem = CreateCompatibleDC(hdc);
                 hbmOld = (HBITMAP)SelectObject(hdcMem, hbmFinish);

                BitBlt(hdcBuffer, 0, 0, rect.right, rect.bottom, hdcMem, 0, 0, SRCCOPY);

                SelectObject(hdcMem, hbmOld);
                DeleteDC(hdcMem);
            }

            BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);

            SelectObject(hdcBuffer, hbmOldBuffer);
            DeleteObject(hbmBuffer);
            DeleteDC(hdcBuffer);
            DeleteObject(hbmFinish);

            SetBkMode(hdc, OPAQUE);
            SetBkColor(hdc, RGB(36, 77, 227));
            SelectObject(hdc, hFont);
            SetTextColor(hdc, RGB(0, 0, 0));
            char buffer[3];
            sprintf(buffer, "%d", level.getScore());
            TextOut(hdc, 180, 20, buffer, strlen(buffer));

            EndPaint(hwnd, &ps);
            break;
        case WM_LBUTTONUP:
            mouseX = LOWORD(lParam);
            mouseY = HIWORD(lParam);
            if(mouseX >= 44 && mouseX <= 256){
                if(mouseY >= 53 && mouseY <= 82){
                    if(powerup)
                        powerup = NULL;
                    if(gate)
                        gate = NULL;

                    speedTimerActive = speedTimerActive ? !speedTimerActive : speedTimerActive;
                    timeTimerActive = timeTimerActive ? !timeTimerActive : timeTimerActive;
                    openGateTimerActive = openGateTimerActive ? !openGateTimerActive : openGateTimerActive;
                    closeGateTimerActive = closeGateTimerActive ? !closeGateTimerActive : closeGateTimerActive;


                    level.getLevel() = level.getLevel() + 1;
                    level.retry();
                    pause = !pause;
                    DeleteObject(hFont);
                    DestroyWindow(hwnd);
                }
                else if(mouseY >= 101 && mouseY <= 128){
                    if(powerup)
                        powerup = NULL;
                    if(gate)
                        gate = NULL;

                    speedTimerActive = speedTimerActive ? !speedTimerActive : speedTimerActive;
                    timeTimerActive = timeTimerActive ? !timeTimerActive : timeTimerActive;
                    openGateTimerActive = openGateTimerActive ? !openGateTimerActive : openGateTimerActive;
                    closeGateTimerActive = closeGateTimerActive ? !closeGateTimerActive : closeGateTimerActive;

                    level.retry();
                    pause = !pause;
                    DeleteObject(hFont);
                    DestroyWindow(hwnd);
                }
                else if(mouseY >= 146 || mouseY <= 176){
                    pause = false;
                    KillTimer(GetParent(hwnd), RANDOM_TIMER);
                    KillTimer(GetParent(hwnd), POWERUP_TIMER);
                    KillTimer(GetParent(hwnd), SCORE_TIMER);
                    level = Level(0);
                    Sleep(50);
                    user->reloadFromDatabase();
                    DeleteObject(selectLevelImage);
                    selectLevelImage = NULL;
                    switch (user->getMaxLevel()) {
                        case 1: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel1.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 2: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel2.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 3: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel3.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 4: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel4.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                        case 5: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel5.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
                    }
                    InvalidateRect(GetParent(hwnd), NULL, TRUE);
                    UpdateWindow(GetParent(hwnd));
                    DestroyWindow(hwnd);
                }
            }
            break;
        default:
            return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}

LRESULT CALLBACK FinalFinishWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    HDC hdc, hdcMem, hdcBuffer;
    PAINTSTRUCT ps;
    RECT rect;
    HBITMAP hbmFinish, hbmOldBuffer, hbmOld, hbmBuffer;
    int mouseX, mouseY;
    static HFONT hFont;
    LOGFONT logFont = {0};
    const TCHAR* fontName = _T("Comic Sans MS");

    switch (message) {
        case WM_CREATE:
            hdc = GetDC(hwnd);
            logFont.lfHeight = -MulDiv(15, GetDeviceCaps(hdc, LOGPIXELSY), 72);
            logFont.lfWeight = FW_SEMIBOLD;
            _tcscpy(logFont.lfFaceName, fontName);

            hFont = CreateFontIndirect(&logFont);
            ReleaseDC(hwnd, hdc);
            break;
        case WM_PAINT:
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);
            hbmFinish = (HBITMAP) LoadImage(NULL, "slike/finalfinish.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

            hdcBuffer = CreateCompatibleDC(hdc);
            hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
            hbmOldBuffer = (HBITMAP)SelectObject(hdcBuffer, hbmBuffer);

            if (hbmFinish) {
                 hdcMem = CreateCompatibleDC(hdc);
                 hbmOld = (HBITMAP)SelectObject(hdcMem, hbmFinish);

                BitBlt(hdcBuffer, 0, 0, rect.right, rect.bottom, hdcMem, 0, 0, SRCCOPY);

                SelectObject(hdcMem, hbmOld);
                DeleteDC(hdcMem);
            }

            BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);

            SelectObject(hdcBuffer, hbmOldBuffer);
            DeleteObject(hbmBuffer);
            DeleteDC(hdcBuffer);
            DeleteObject(hbmFinish);

            SetBkMode(hdc, OPAQUE);
            SetBkColor(hdc, RGB(36, 77, 227));
            SelectObject(hdc, hFont);
            SetTextColor(hdc, RGB(0, 0, 0));
            char buffer[3];
            char buffer2[5];
            sprintf(buffer, "%d", level.getScore());
            TextOut(hdc, 170, 43, buffer, strlen(buffer));
            sprintf(buffer2, "%d", user->getTotalScore(hwnd));
            TextOut(hdc, 214, 64, buffer2, strlen(buffer2));

            EndPaint(hwnd, &ps);
            break;
        case WM_LBUTTONUP:
            mouseX = LOWORD(lParam);
            mouseY = HIWORD(lParam);
            if(mouseX >= 44 && mouseX <= 256){
                if(mouseY >= 101 && mouseY <= 128){
                    if(powerup)
                        powerup = NULL;
                    if(gate)
                        gate = NULL;

                    speedTimerActive = speedTimerActive ? !speedTimerActive : speedTimerActive;
                    timeTimerActive = timeTimerActive ? !timeTimerActive : timeTimerActive;
                    openGateTimerActive = openGateTimerActive ? !openGateTimerActive : openGateTimerActive;
                    closeGateTimerActive = closeGateTimerActive ? !closeGateTimerActive : closeGateTimerActive;

                    level.retry();
                    pause = !pause;
                    DestroyWindow(hwnd);
                }
                else if(mouseY >= 146 || mouseY <= 176){
                    pause = false;
                    KillTimer(GetParent(hwnd), RANDOM_TIMER);
                    KillTimer(GetParent(hwnd), POWERUP_TIMER);
                    KillTimer(GetParent(hwnd), SCORE_TIMER);
                    level = Level(0);
                    InvalidateRect(GetParent(hwnd), NULL, TRUE);
                    UpdateWindow(GetParent(hwnd));
                    DestroyWindow(hwnd);
                }
            }
            break;
        default:
            return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}

LRESULT CALLBACK LeaderboardWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    static std::vector<Player> players;
    bool leaderboardDataLoaded;
    HDC hdc, hdcMem, hdcBuffer;
    PAINTSTRUCT ps;
    RECT rect;
    HBITMAP hbmBg, hbmOldBuffer, hbmOld, hbmBuffer;
    int mouseX, mouseY;
    static HFONT hFont;
    LOGFONT logFont = {0};
    const TCHAR* fontName = _T("Comic Sans MS");

    switch (message) {
        case WM_CREATE:
            hdc = GetDC(hwnd);
            logFont.lfHeight = -MulDiv(11, GetDeviceCaps(hdc, LOGPIXELSY), 72);
            logFont.lfWeight = FW_SEMIBOLD;
            _tcscpy(logFont.lfFaceName, fontName);
            hFont = CreateFontIndirect(&logFont);
            leaderboardDataLoaded = false;
            players.clear();
            PostMessage(hwnd, WM_USER, 0, 0);
            ReleaseDC(hwnd, hdc);
            break;
        case WM_USER:
            if (!leaderboardDataLoaded && user) {
                players = user->getTopPlayers(hwnd);
                leaderboardDataLoaded = true;
            }
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        case WM_PAINT:  {
            hdc = BeginPaint(hwnd, &ps);
            GetClientRect(hwnd, &rect);
            hbmBg = (HBITMAP) LoadImage(NULL, "slike/leaderboard.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

            hdcBuffer = CreateCompatibleDC(hdc);
            hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
            hbmOldBuffer = (HBITMAP)SelectObject(hdcBuffer, hbmBuffer);

            if (hbmBg) {
                hdcMem = CreateCompatibleDC(hdc);
                hbmOld = (HBITMAP)SelectObject(hdcMem, hbmBg);

                BitBlt(hdcBuffer, 0, 0, rect.right, rect.bottom, hdcMem, 0, 0, SRCCOPY);

                SelectObject(hdcMem, hbmOld);
                DeleteDC(hdcMem);
            }

            BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);

            SelectObject(hdcBuffer, hbmOldBuffer);
            DeleteObject(hbmBuffer);
            DeleteDC(hdcBuffer);
            DeleteObject(hbmBg);

            SetBkMode(hdc, OPAQUE);
            SetBkColor(hdc, RGB(247, 167, 53));
            SelectObject(hdc, hFont);
            SetTextColor(hdc, RGB(255, 255, 255));
            char buffer[30];
            int yPos = 155;
            for(int i = 0; i < players.size(); i++) {
                sprintf(buffer, "%s", players.at(i).username.c_str());
                TextOut(hdc, 103, yPos + i*43, buffer, strlen(buffer));
            }

            SetBkColor(hdc, RGB(196, 98, 0));
            char buffer2[5];
            yPos = 155;
            for(int i = 0; i < players.size(); i++) {
                int score = players.at(i).totalScore;
                if(score < 0)
                    score = 0;
                sprintf(buffer2, "%d", score);
                TextOut(hdc, 269, yPos + i*43, buffer2, strlen(buffer2));
            }

            EndPaint(hwnd, &ps);
            break;
        }
        case WM_LBUTTONDOWN:
            if(LOWORD(lParam) >= 332 && LOWORD(lParam) <= 332 + 30 && HIWORD(lParam) >= 68 && HIWORD(lParam) <= 68 + 30)
                DestroyWindow(hwnd);
            break;
        case WM_DESTROY:
            players.clear();
            hLeaderboard = NULL;
            break;
        default:
            return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}
