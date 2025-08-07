#include "utils.h"
#include "winput.h"
#include <vector>
#include <string>
#include <iostream>
#include <Windows.h>
#include <iomanip>
#include <array>
#include <thread>
#include <chrono>
#include <ctime>


POINT BattleBlackPixel{ 36, 149 };
POINT BattleBlackPixelMouse{ 29, 122 };
POINT PrimeiroSlotDLoot{ 1743, 404 };
POINT PesDoBoneco{ 950, 500 };
POINT InicioListaDeAtk{ 8, 99 };
POINT FimListaDeAtk{ 178, 330 };
POINT BotaoChatAberto{ 1687,1038 };
POINT BotaoChatAbertoMouse{ 1680,1031 };
POINT CloseLootBox = { 1912,281 };


DWORD CorVermelhoPikamon = 0xFFFF0000;
DWORD CorPretoPikamon = 0xFF000000;
DWORD CorChatAberto = 0xFFCBB14F;
DWORD CorBotaoLoot = 0x004EBFEA;

std::thread threadAutoKS, threadAutoPesca, threadAutoAtaque, threadAutoStack, threadAutoMansion, threadAutoKSEmArea, threadAutoTarget, threadLeavanny;

bool runningAutoKS = false;
bool runningAutoPesca = false;
bool runningAutoAtaque = false;
bool runningAutoKSEmArea = false;
bool runningAutoStack = false;
bool runningAutoMansion = false;
bool runningAutoTarget = false;
bool runningLeavanny = false;


int MinKSArea = -1;
int SegKSArea = -1;
int MiliKSArea = -1;
int proximoMinuto = -1;

std::wstring gCmdOutput;




void pressKey(HWND hwnd, int key)
{
    PostMessage(hwnd, WM_KEYDOWN, key, 0);
    PostMessage(hwnd, WM_KEYUP, key, 0);
    Sleep(1);
}

void PrintScreen(HWND hwnd)
{
    int ScreenX = 1920;
    int ScreenY = 1080;

    HDC hdcSource = GetWindowDC(hwnd);
    HDC hdcMemory = CreateCompatibleDC(hdcSource);
    HBITMAP hBitmap = CreateCompatibleBitmap(hdcSource, ScreenX, ScreenY);
    BYTE* ScreenData = (BYTE*)HeapAlloc(GetProcessHeap(), 0, static_cast<size_t>(4 * ScreenX * ScreenY));

    if (!ScreenData || !hdcMemory || !hBitmap || !hdcSource) return;

    SelectObject(hdcMemory, hBitmap);

    BITMAPINFOHEADER bmi = { sizeof(BITMAPINFOHEADER), ScreenX, -ScreenY, 1, 32, BI_RGB, 0, 0, 0, 0, 0 };

    BitBlt(hdcMemory, 0, 0, ScreenX, ScreenY, hdcSource, 0, 0, SRCCOPY);
    GetDIBits(hdcMemory, hBitmap, 0, ScreenY, ScreenData, (BITMAPINFO*)&bmi, DIB_RGB_COLORS);

    OpenClipboard(hwnd);
    EmptyClipboard();
    SetClipboardData(CF_BITMAP, hBitmap);
    CloseClipboard();

    DeleteObject(hBitmap);
    DeleteDC(hdcMemory);
    ReleaseDC(hwnd, hdcSource);
    HeapFree(GetProcessHeap(), 0, ScreenData);
}

DWORD GetPixelColor(HWND hwnd, int x, int y)
{
    HDC hdcSource = GetWindowDC(hwnd);
    HDC hdcMemory = CreateCompatibleDC(hdcSource);
    HBITMAP hBitmap = CreateCompatibleBitmap(hdcSource, 1, 1);
    BYTE* ScreenData = (BYTE*)HeapAlloc(GetProcessHeap(), 0, static_cast<size_t>(4));

    if (!ScreenData || !hdcMemory || !hBitmap || !hdcSource) return -1;

    SelectObject(hdcMemory, hBitmap);

    BITMAPINFOHEADER bmi = { sizeof(BITMAPINFOHEADER), 1, -1, 1, 32, BI_RGB, 0, 0, 0, 0, 0 };

    BitBlt(hdcMemory, 0, 0, 1, 1, hdcSource, x, y, SRCCOPY);

    GetDIBits(hdcMemory, hBitmap, 0, 1, ScreenData, (BITMAPINFO*)&bmi, DIB_RGB_COLORS);

    DWORD result = *(DWORD*)&ScreenData[0];

    DeleteObject(hBitmap);
    DeleteDC(hdcMemory);
    ReleaseDC(hwnd, hdcSource);
    HeapFree(GetProcessHeap(), 0, ScreenData);

    return result;
}

bool CheckColorInArea(HWND hwnd, int startX, int startY, int width, int height, DWORD targetColor)
{
    HDC hdcWindow = GetDC(hwnd);
    HDC hdcMem = CreateCompatibleDC(hdcWindow);
    HBITMAP hBitmap = CreateCompatibleBitmap(hdcWindow, width, height);
    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hdcMem, hBitmap);
    BYTE* ScreenData = (BYTE*)HeapAlloc(GetProcessHeap(), 0, static_cast<size_t>(4 * width * height));

    if (!hdcWindow || !hdcMem || !hBitmap || !hOldBitmap || !ScreenData) return false;

    BITMAPINFOHEADER bmi = { sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB, 0, 0, 0, 0, 0 };

    BitBlt(hdcMem, 0, 0, width, height, hdcWindow, startX, startY, SRCCOPY);
    GetDIBits(hdcMem, hBitmap, 0, height, ScreenData, (BITMAPINFO*)&bmi, DIB_RGB_COLORS);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int index = 4 * (y * width + x);
            DWORD pixel = *(DWORD*)&ScreenData[index];

            if (targetColor == pixel)
            {
                SelectObject(hdcMem, hOldBitmap);
                DeleteObject(hBitmap);
                DeleteDC(hdcMem);
                ReleaseDC(hwnd, hdcWindow);
                HeapFree(GetProcessHeap(), 0, ScreenData);
                return true;
            }
        }
    }

    SelectObject(hdcMem, hOldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(hwnd, hdcWindow);
    HeapFree(GetProcessHeap(), 0, ScreenData);

    return false;
}

bool CheckBattle(HWND hwnd) 
{
    return GetPixelColor(hwnd, BattleBlackPixel.x, BattleBlackPixel.y) == CorPretoPikamon;
}

bool CheckIfTarget(HWND hwnd) 
{
    return CheckColorInArea(hwnd, InicioListaDeAtk.x, InicioListaDeAtk.y, FimListaDeAtk.x, FimListaDeAtk.y, CorVermelhoPikamon);
}

void TargetFirst(HWND hwnd)
{
    if (!CheckIfTarget(hwnd))
    {
        WInput::SendClick(BattleBlackPixelMouse);
    }
}

void CheckBattleAndTarget(HWND hwnd)
{
    if (!CheckIfTarget(hwnd)) //andre pezinho type of code...
    {
        pressKey(hwnd, 0xDD);
    }
}

bool CheckBattleAndTarget2(HWND hwnd)
{
    bool retn;
    if (retn = (CheckBattle(hwnd)))
    {
        WInput::SimulateMouseClickAt(hwnd, BattleBlackPixelMouse);
    }
    return retn;
}

void FullHit(HWND hwnd)
{
    pressKey(hwnd, VK_F1);
    pressKey(hwnd, VK_F2);
}

bool CheckChatOpen(HWND hwnd)
{
    return GetPixelColor(hwnd, BotaoChatAberto.x, BotaoChatAberto.y) == CorChatAberto;
}

void AutoKSAway(HWND hwnd)
{
    SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
    while (runningAutoKS)
    {
        if (!CheckBattle(hwnd))
        {
            pressKey(hwnd, VK_F1);
            continue;
        }
        pressKey(hwnd, 0xDD);
        pressKey(hwnd, VK_F3);
    }
}

void AutoTarget(HWND hwnd)
{
    while (runningAutoTarget)
    {
        if (CheckBattle(hwnd))
        {
            CheckBattleAndTarget(hwnd);
        }
    }
}

void AutoAtaque(HWND hwnd)
{
    if (CheckBattle(hwnd))
    {
        CheckBattleAndTarget(hwnd);
    }
    FullHit(hwnd);
}

void AtaqueSempre(HWND hwnd)
{
    while (runningAutoAtaque)
    {
        pressKey(hwnd, VK_F2);
    }
}

void Stack(HWND hwnd)
{
    while (runningAutoStack)
    {
        pressKey(hwnd, VK_F1);
    }
}
void AutoPesca(HWND hwnd)
{
    while (runningAutoPesca)
    {
        if (!CheckBattle(hwnd))
        {
            pressKey(hwnd, VK_F1);
            continue;
        }
        FullHit(hwnd);
        Sleep(520);
    }
}

void MansionAway(HWND hwnd)
{
    while (runningAutoMansion)
    {
        if (!CheckBattle(hwnd))
        {
            pressKey(hwnd, VK_F1);
            continue;
        }
        CheckBattleAndTarget(hwnd);
        FullHit(hwnd);
    }
}

void KsEmArea(HWND hwnd)
{
    using namespace std::chrono;

    SYSTEMTIME st;
    bool iniciouTimer = false;
    bool f8Pressionado = false;
    bool f9Pressionado = false;

    system_clock::time_point horarioInicial;

    while (runningAutoKSEmArea)
    {
        GetLocalTime(&st);

        auto agora = system_clock::now();
        auto msPart = duration_cast<milliseconds>(agora.time_since_epoch()) % 1000;
        std::time_t tt = system_clock::to_time_t(agora);
        std::tm tmNow;
        localtime_s(&tmNow, &tt);

        if (!iniciouTimer && CheckBattle(hwnd))
        {
            iniciouTimer = true;
            horarioInicial = agora;

            std::wstringstream ss;
            ss << std::put_time(&tmNow, L"%H:%M:%S") << L"."
                << std::setw(3) << std::setfill(L'0') << msPart.count();

            gCmdOutput = ss.str();
            std::wcout << ss.str();
        }

        int alvoMs = MiliKSArea - 33; 
        int alvoSeg = SegKSArea;
        if (alvoMs < 0) {
            alvoMs += 1000;
            alvoSeg = (SegKSArea == 0) ? 59 : SegKSArea - 1;
        }


        bool minutoOK = (st.wMinute == MinKSArea);
        bool segundoOK = (st.wSecond == SegKSArea);
        bool miliOK = (st.wMilliseconds >= alvoMs && st.wMilliseconds < alvoMs + 25);

        bool miliF8OK = (st.wMilliseconds >= alvoMs - 3 && st.wMilliseconds <= alvoMs + 3);
        
        int  valorAlvo = alvoSeg;
        int segundosRestantes = ((valorAlvo)-st.wSecond + 60) % 60;

        if (segundosRestantes > 10)
        {
            PostMessage(hwnd, WM_KEYDOWN, VK_F2, 0);
            PostMessage(hwnd, WM_KEYUP, VK_F2, 0);
        }

        PostMessage(hwnd, WM_KEYDOWN, VK_F1, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F4, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F5, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F6, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F7, 0);

        if (minutoOK && segundoOK)
        {
            if (miliF8OK && !f8Pressionado)
            {
                pressKey(hwnd, VK_F8);
                f8Pressionado = true;
            }

            if (miliOK && !f9Pressionado)
            {
                pressKey(hwnd, VK_F9);
                f9Pressionado = true;
            }

            if (!miliF8OK && !miliOK)
            {
                f8Pressionado = false;
                f9Pressionado = false;
            }
        }
        else
        {
            f8Pressionado = false;
            f9Pressionado = false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    PostMessage(hwnd, WM_KEYUP, VK_F1, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F4, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F5, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F6, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F7, 0);
    Sleep(1);
} 

void Leavanny(HWND hwnd)
{
    SYSTEMTIME st;
    bool iniciouTimer = false;
    LARGE_INTEGER freq, inicio, agora;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&inicio);

    while (runningLeavanny)
    {
        GetLocalTime(&st);
        QueryPerformanceCounter(&agora);

        PostMessage(hwnd, WM_KEYDOWN, VK_F1, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F4, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F5, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F6, 0);
        PostMessage(hwnd, WM_KEYDOWN, VK_F7, 0);

        if (!iniciouTimer && CheckBattle(hwnd))
        {
            iniciouTimer = true;

            wchar_t buffer[100];
            swprintf(buffer, 100, L"NASCIMENTO: %02d:%02d:%02d.%03d\n",
                st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
            gCmdOutput = buffer;
            std::wcout << buffer;
        }

        int alvoMs = MiliKSArea - 33;
        int alvoSeg = SegKSArea;
        if (alvoMs < 0)
        {
            alvoMs += 1000;
            alvoSeg = (SegKSArea == 0) ? 59 : SegKSArea - 1;
        }

        bool segundoCorreto = (st.wSecond == alvoSeg);
        bool msCorreto = (st.wMilliseconds >= alvoMs - 5 &&
            st.wMilliseconds <= alvoMs + 5);

        int  valorAlvo = alvoSeg;
        int segundosRestantes = ((valorAlvo)-st.wSecond + 60) % 60;

        if (segundosRestantes > 10)
        {
            PostMessage(hwnd, WM_KEYDOWN, VK_F2, 0);
            PostMessage(hwnd, WM_KEYUP, VK_F2, 0);
        }


        if (segundoCorreto && msCorreto)
        {
            SendMessage(hwnd, WM_KEYDOWN, VK_F9, 0);
            SendMessage(hwnd, WM_KEYUP, VK_F9, 0);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    PostMessage(hwnd, WM_KEYUP, VK_F1, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F4, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F5, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F6, 0);
    PostMessage(hwnd, WM_KEYUP, VK_F7, 0);
}
