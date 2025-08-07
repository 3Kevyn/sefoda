#include "winput.h"

namespace WInput {
    INPUT kbdUpInput = {};
    INPUT kbdDownInput = {};
    INPUT mouInput = {};
    KeyType keyType = KEY_SCAN;

    void ConfigInput(KeyType kt) {
        keyType = kt;

        kbdUpInput.type = INPUT_KEYBOARD;
        kbdUpInput.ki.dwFlags = kt == KEY_SCAN ? KEYEVENTF_KEYUP | KEYEVENTF_SCANCODE : KEYEVENTF_KEYUP;

        kbdDownInput.type = INPUT_KEYBOARD;
        kbdDownInput.ki.dwFlags = kt == KEY_SCAN ? KEYEVENTF_SCANCODE : 0;
    }

    void SendClick(POINT pt) {
        INPUT inputs[3] = {};

        inputs[0].type = INPUT_MOUSE;
        inputs[0].mi.dx = pt.x * AbsW();
        inputs[0].mi.dy = pt.y * AbsH();
        inputs[0].mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;

        inputs[1].type = INPUT_MOUSE;
        inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

        inputs[2].type = INPUT_MOUSE;
        inputs[2].mi.dwFlags = MOUSEEVENTF_LEFTUP;

        SendInput(3, inputs, sizeof(INPUT));
    }


    void SendClickRight(POINT pt) {
        mouInput.mi.dx = pt.x * AbsW();
        mouInput.mi.dy = pt.y * AbsH();
        mouInput.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
        SendInput(1, &mouInput, sizeof(INPUT));

        mouInput.mi.dwFlags = MOUSEEVENTF_RIGHTDOWN;
        SendInput(1, &mouInput, sizeof(INPUT));

        mouInput.mi.dwFlags = MOUSEEVENTF_RIGHTUP;
        SendInput(1, &mouInput, sizeof(INPUT));
    }

    void SendMouseTo(POINT pt) {
        mouInput.mi.dx = pt.x * AbsW();
        mouInput.mi.dy = pt.y * AbsH();
        mouInput.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
        SendInput(1, &mouInput, sizeof(INPUT));
    }

    void LockMouse() {
        RECT rect;
        GetCursorPos((POINT*)&rect);
        rect.right = rect.left + 1;
        rect.bottom = rect.top + 1;
        ClipCursor(&rect);
    }

    void UnlockMouse() {
        ClipCursor(NULL);
    }

    void SimulateMouseClickAt(HWND hwnd, POINT pt) {
        ClientToScreen(hwnd, &pt);
        SendClick(pt);
    }

    void SimulateMouseClickAtR(HWND hwnd, POINT pt) {
        ClientToScreen(hwnd, &pt);
        SendClickRight(pt);
    }

    void MouseMoveToScreen(HWND hwnd, POINT pt)
    {
        ClientToScreen(hwnd, &pt);
        SendMouseTo(pt);
    }

    void ClickAtRWCtrl(HWND hwnd, POINT pt) {
        ClientToScreen(hwnd, &pt);
        keybd_event(VK_CONTROL, 0, 0, 0);
        SetCursorPos(pt.x, pt.y);
        mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, 0);
        Sleep(50);
        mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
        keybd_event(VK_CONTROL, 0, KEYEVENTF_KEYUP, 0);
    }
}
