#pragma once
#include <Windows.h>

enum KeyType {
    KEY_SCAN,
    KEY_VIRTUAL
};

namespace WInput {
    extern INPUT kbdUpInput;
    extern INPUT kbdDownInput;
    extern INPUT mouInput;
    extern KeyType keyType;

    inline int AbsW() { return 65536 / GetSystemMetrics(SM_CXSCREEN); }
    inline int AbsH() { return 65536 / GetSystemMetrics(SM_CYSCREEN); }

    void ConfigInput(KeyType kt);

    void SendClick(POINT pt);
    void SendClickRight(POINT pt);
    void SendMouseTo(POINT pt);
    void LockMouse();
    void UnlockMouse();
    void SimulateMouseClickAt(HWND hwnd, POINT pt);
    void SimulateMouseClickAtR(HWND hwnd, POINT pt);
    void MouseMoveToScreen(HWND hwnd, POINT pt);
    void ClickAtRWCtrl(HWND hwnd, POINT pt);

}
