#include <windows.h>
#include <psapi.h>
#include <hidusage.h>
#include "utils.h"
#include "winput.h"
#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <io.h>     
#include <fcntl.h>
#include <sal.h>


#pragma comment(lib, "winmm.lib")

HINSTANCE hInst;
LPCWSTR szWindowClass = L"MinhaJanela";
LPCWSTR szTitle = L"Kev 1.0";
HWND hwndJogo = NULL;
HWND  hCheckAutoKS, hCheckAutoPesca, hCheckAutoAtaque, hCheckAutoKSEmArea, hCheckAutoStack, hCheckAutoMansion, hEditMinKSArea, hEditSegKSArea, hEditMiliKSArea, hCMDHorario, hAtualizar, hCheckAutoTarget, hCheckLeavanny;
std::vector<HWND> janelasOTP;
std::vector<std::wstring> nomesJanelas;



const wchar_t* wcsistr(const wchar_t* haystack, const wchar_t* needle)
{
    if (!*needle) return haystack;

    for (const wchar_t* p = haystack; *p; ++p)
    {
        const wchar_t* h = p;
        const wchar_t* n = needle;

        while (*h && *n)
        {
            wchar_t ch1 = *h;
            wchar_t ch2 = *n;

            if (ch1 >= L'A' && ch1 <= L'Z') ch1 |= 0x20;
            if (ch2 >= L'A' && ch2 <= L'Z') ch2 |= 0x20;

            if (ch1 != ch2) break;

            ++h;
            ++n;
        }

        if (!*n) return p;
    }

    return nullptr;
}

BOOL GetWindowExecutableName(HWND hwnd, WCHAR* nameBuffer)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0)
    {
        return 0;
    }

    HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (!hProcess)
    {
        return 0;
    }

    GetModuleBaseName(hProcess, nullptr, nameBuffer, MAX_PATH);
    CloseHandle(hProcess);

    return 1;
}

BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lParam)
{
    WCHAR title[256] = {};
    WCHAR exeName[MAX_PATH] = {};

    if (!IsWindowVisible(hwnd)) return TRUE;

    GetWindowTextW(hwnd, title, 256);
    GetWindowExecutableName(hwnd, exeName);


    if (_wcsicmp(exeName, L"otpdx.exe") == 0)
    {
        janelasOTP.push_back(hwnd);
        nomesJanelas.push_back(title);
    }

    return TRUE;
}

bool IsChecked(HWND hCheck) {
    return SendMessage(hCheck, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

void AtualizarListaDeJanelas(HWND hWnd)
{
    janelasOTP.clear();
    nomesJanelas.clear();

    EnumWindows(EnumWindowsProc, 0);

    HWND hListBox = GetDlgItem(hWnd, 100);
    SendMessage(hListBox, LB_RESETCONTENT, 0, 0);

    for (size_t i = 0; i < nomesJanelas.size(); ++i)
    {
        std::wstring item = L"[" + std::to_wstring(i + 1) + L"] " + nomesJanelas[i];
        SendMessage(hListBox, LB_ADDSTRING, 0, (LPARAM)item.c_str());
    }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_CREATE:
        
        hCheckAutoKS = CreateWindowW(L"BUTTON", L"AutoKS", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 5, 200, 25, hWnd, (HMENU)1, hInst, nullptr);

        hCheckAutoPesca = CreateWindowW(L"BUTTON", L"AutoPesca", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 35, 200, 25, hWnd, (HMENU)2, hInst, nullptr);

        hCheckAutoKSEmArea = CreateWindowW(L"BUTTON", L"Gible", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 65, 200, 25, hWnd, (HMENU)3, hInst, nullptr);

        hCheckAutoMansion = CreateWindowW(L"BUTTON", L"Auto-Mansion", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 95, 200, 25, hWnd, (HMENU)4, hInst, nullptr);

        hCheckAutoStack = CreateWindowW(L"BUTTON", L"Stack", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 125, 200, 25, hWnd, (HMENU)5, hInst, nullptr);

        hCheckAutoAtaque = CreateWindowW(L"BUTTON", L"Ataque", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 155, 200, 25, hWnd, (HMENU)6, hInst, nullptr);

        hCheckAutoTarget = CreateWindowW(L"BUTTON", L"Target", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 185, 200, 25, hWnd, (HMENU)7, hInst, nullptr);
        
        hCheckLeavanny = CreateWindowW(L"BUTTON", L"Leavanny", WS_VISIBLE | WS_CHILD | BS_AUTOCHECKBOX,
            20, 215, 200, 25, hWnd, (HMENU)8, hInst, nullptr);

        hEditMinKSArea = CreateWindowW(L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL,
            20, 275, 30, 20,
            hWnd, (HMENU)7, hInst, nullptr);

        hEditSegKSArea = CreateWindowW(L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL,
            70, 275, 30, 20,
            hWnd, (HMENU)8, hInst, nullptr);
        
        hAtualizar = CreateWindowW(L"BUTTON", L"Atualizar",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            250, 165, 100, 30, 
            hWnd, (HMENU)104, hInst, nullptr);

        hEditMiliKSArea = CreateWindowW(L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER | ES_AUTOHSCROLL,
            120, 275, 40, 20,
            hWnd, (HMENU)9, hInst, nullptr);

        hCMDHorario = CreateWindowW(L"EDIT", L"",
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY,
            250, 200, 300, 80, hWnd, (HMENU)103, hInst, nullptr);

        CreateWindowW(L"STATIC", L"Min:", WS_VISIBLE | WS_CHILD, 20, 250, 30, 20, hWnd, NULL, NULL, NULL);
        CreateWindowW(L"STATIC", L"Seg:", WS_VISIBLE | WS_CHILD, 70, 250, 30, 20, hWnd, NULL, NULL, NULL);
        CreateWindowW(L"STATIC", L"MS:", WS_VISIBLE | WS_CHILD, 120, 250, 30, 20, hWnd, NULL, NULL, NULL);


        CreateWindowW(L"LISTBOX", nullptr,
            WS_VISIBLE | WS_CHILD | WS_BORDER | LBS_NOTIFY,
            250, 20, 200, 120,
            hWnd, (HMENU)100, hInst, nullptr);

        CreateWindowW(L"STATIC", L"Selecionado: Nenhum",
            WS_VISIBLE | WS_CHILD,
            250, 140, 300, 20,
            hWnd, (HMENU)101, hInst, nullptr);
        AtualizarListaDeJanelas(hWnd);
        break;

    case WM_INPUT:
    {
        WCHAR exeName[MAX_PATH] = {};
        HWND fgWnd = GetForegroundWindow();
        GetWindowExecutableName(fgWnd, exeName);
        if (wcsistr(exeName, L"otpdx.exe") == nullptr) break;

        UINT dwSize = 0;
        GetRawInputData((HRAWINPUT)lParam, RID_INPUT, nullptr, &dwSize, sizeof(RAWINPUTHEADER));
        RAWINPUT* raw = (RAWINPUT*)HeapAlloc(GetProcessHeap(), 0, dwSize);
        if (!raw) break;

        if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, raw, &dwSize, sizeof(RAWINPUTHEADER)) == dwSize)
        {
            if (raw->header.dwType == RIM_TYPEKEYBOARD)
            {
                RAWKEYBOARD& keyboard = raw->data.keyboard;
                if (!CheckChatOpen(hwndJogo) && (keyboard.Flags & RI_KEY_BREAK) == 0)
                {
                    switch (keyboard.VKey)
                    {
                    case 0x45: AutoAtaque(hwndJogo); break;
                    }
                }
            }
        }

        HeapFree(GetProcessHeap(), 0, raw);
        break;
    }

    case WM_COMMAND:
    {
        using namespace std::chrono;

        int id = LOWORD(wParam);
        int notif = HIWORD(wParam);
        HWND hControl = (HWND)lParam;
        std::wstringstream dbg;
        dbg << L"WM_COMMAND - id: " << LOWORD(wParam) << L", notif: " << HIWORD(wParam) << L"\n";
        OutputDebugStringW(dbg.str().c_str());

        auto agora = system_clock::now();

        auto msPart = duration_cast<milliseconds>(
            agora.time_since_epoch()) % 1000;

        std::time_t tt = system_clock::to_time_t(agora);
        std::tm    tmNow;
        localtime_s(&tmNow, &tt);

        if (id == 100 && notif == LBN_SELCHANGE)
        {
            int index = (int)SendMessage(hControl, LB_GETCURSEL, 0, 0);
            if (index >= 0 && index < (int)janelasOTP.size())
            {
                hwndJogo = janelasOTP[index];
                std::wcout << L"[INFO] hwndJogo atualizado para: " << nomesJanelas[index] << std::endl;

                std::wstring texto = L"Selecionado: " + nomesJanelas[index];
                SetWindowTextW(GetDlgItem(hWnd, 101), texto.c_str());
            }
            return 0;
        }

        if ((id == 7 || id == 8 || id == 9) && notif == EN_CHANGE)
        {
            wchar_t buf[8] = {};

            GetWindowTextW(hEditMinKSArea, buf, 8);
            MinKSArea = _wtoi(buf);

            GetWindowTextW(hEditSegKSArea, buf, 8);
            SegKSArea = _wtoi(buf);

            GetWindowTextW(hEditMiliKSArea, buf, 8);
            MiliKSArea = _wtoi(buf);

            using namespace std::chrono;
            auto now = system_clock::now();
            auto t = system_clock::to_time_t(now);
            std::tm tmNow;
            localtime_s(&tmNow, &t);
            auto msPart = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;

            return 0;
        }

        switch (id)
        {
        case 1: // AutoKS
            if (IsChecked(hCheckAutoKS) && !runningAutoKS) 
            {
                runningAutoKS = true;
                threadAutoKS = std::thread(AutoKSAway, hwndJogo);
            }
            else if (!IsChecked(hCheckAutoKS) && runningAutoKS) 
            {
                runningAutoKS = false;
                if (threadAutoKS.joinable()) threadAutoKS.join();
            }
            break;

        case 2: // AutoPesca
            if (IsChecked(hCheckAutoPesca) && !runningAutoPesca) 
            {
                runningAutoPesca = true;
                threadAutoPesca = std::thread(AutoPesca, hwndJogo);
            }
            else if (!IsChecked(hCheckAutoPesca) && runningAutoPesca) 
            {
                runningAutoPesca = false;
                if (threadAutoPesca.joinable()) threadAutoPesca.join();
            }
            break;

        case 3:   // Gible
            if (IsChecked(hCheckAutoKSEmArea) && !runningAutoKSEmArea)
            {
                runningAutoKSEmArea = true;
                threadAutoKSEmArea = std::thread(KsEmArea, hwndJogo);
            }
            else if (!IsChecked(hCheckAutoKSEmArea) && runningAutoKSEmArea)
            {
                runningAutoKSEmArea = false;
                if (threadAutoKSEmArea.joinable()) threadAutoKSEmArea.join();
            }
            break;

        case 4: // AutoMansionAway
            if (IsChecked(hCheckAutoMansion) && !runningAutoMansion)
            {
                runningAutoMansion = true;
                threadAutoMansion = std::thread(MansionAway, hwndJogo);
            }
            else if (!IsChecked(hCheckAutoMansion) && runningAutoMansion)
            {
                runningAutoMansion = false;
                if (threadAutoMansion.joinable()) threadAutoMansion.join();
            }
            break;

        case 5: // Stack  
            if (IsChecked(hCheckAutoStack) && !runningAutoStack) 
            {
                runningAutoStack = true;
                threadAutoStack = std::thread(Stack, hwndJogo);
            }
            else if (!IsChecked(hCheckAutoStack) && runningAutoStack) 
            {
                runningAutoStack = false;
                if (threadAutoStack.joinable()) threadAutoStack.join();
            }
            break;

        case 6: // AtaqueSempre
            if (IsChecked(hCheckAutoAtaque) && !runningAutoAtaque) 
            {
                runningAutoAtaque = true;
                threadAutoAtaque = std::thread(AtaqueSempre, hwndJogo);
            }
            else if (!IsChecked(hCheckAutoAtaque) && runningAutoAtaque) 
            {
                runningAutoAtaque = false;
                if (threadAutoAtaque.joinable()) threadAutoAtaque.join();
            }
            break;
        
        case 7: // Target
            if (IsChecked(hCheckAutoTarget) && !runningAutoTarget)
            {
                runningAutoTarget = true;
                threadAutoTarget = std::thread(AutoTarget, hwndJogo);
            }
            else if (!IsChecked(hCheckAutoTarget) && runningAutoTarget)
            {
                runningAutoTarget = false;
                if (threadAutoTarget.joinable()) threadAutoTarget.join();
            }
            break;

        case 8: // Leavanny
            if (IsChecked(hCheckLeavanny) && !runningLeavanny)
            {
                runningLeavanny = true;
                threadLeavanny = std::thread(Leavanny, hwndJogo);
            }
            else if (!IsChecked(hCheckLeavanny) && runningLeavanny)
            {
                runningLeavanny = false;
                if (threadLeavanny.joinable()) threadLeavanny.join();
            }
            break;

        case 104:
            AtualizarListaDeJanelas(hWnd);
            break;
        case 103:
            SetWindowTextW(hCMDHorario, gCmdOutput.c_str());
            break;
        }
        break;
    }

    case WM_DESTROY:
        runningAutoKS = false;
        runningAutoPesca = false;
        runningAutoAtaque = false;

        if (threadAutoKS.joinable()) threadAutoKS.join();
        if (threadAutoPesca.joinable()) threadAutoPesca.join();
        if (threadAutoAtaque.joinable()) threadAutoAtaque.join();

        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, uMsg, wParam, lParam);
    }
    return 0;
}

WORD RegisterWindow()
{
    WNDCLASS wc = { 0, WndProc, 0, 0, GetModuleHandle(NULL), LoadIcon(GetModuleHandle(NULL), IDI_APPLICATION), LoadCursor(NULL, IDC_ARROW), NULL, NULL, L"KevynBots"};
    return RegisterClass(&wc);
}

BOOL RegisterRawInput(HWND hwnd)
{
    RAWINPUTDEVICE rid[2];
    rid[0] = { HID_USAGE_PAGE_GENERIC, HID_USAGE_GENERIC_KEYBOARD, RIDEV_INPUTSINK, hwnd };
    rid[1] = { HID_USAGE_PAGE_GENERIC, HID_USAGE_GENERIC_MOUSE, RIDEV_INPUTSINK, hwnd };
    return RegisterRawInputDevices(rid, 2, sizeof(RAWINPUTDEVICE));
}

void MonitorarJanelaJogo()
{
    HWND hwndAnterior = nullptr;

    while (true)
    {
        if (!hwndJogo || !IsWindow(hwndJogo))
        {
            hwndJogo = nullptr;
            EnumWindows(EnumWindowsProc, NULL);
        }

        if (hwndJogo && hwndJogo != hwndAnterior)
        {
            hwndAnterior = hwndJogo;

            DWORD pid = 0;
            GetWindowThreadProcessId(hwndJogo, &pid);

            HANDLE hProcess = OpenProcess(PROCESS_SET_INFORMATION | PROCESS_QUERY_INFORMATION, FALSE, pid);
            if (hProcess)
            {
                if (SetPriorityClass(hProcess, HIGH_PRIORITY_CLASS))
                {
                    std::cout << "[INFO] Prioridade do processo do jogo alterada com sucesso!" << std::endl;
                }
                else
                {
                    std::cout << "[ERRO] Falha ao alterar prioridade. Erro: " << GetLastError() << std::endl;
                }
                CloseHandle(hProcess);
            }
            else
            {
                std::cout << "[ERRO] Não foi possível abrir o processo do jogo. Erro: " << GetLastError() << std::endl;
            }
        }

        Sleep(1000);
    }
}

/*
void InicializarConsole()
{
    static bool consoleInicializado = false;
    if (consoleInicializado) return;

    AllocConsole();
    FILE* fp;

    // redireciona stdout/stderr
    freopen_s(&fp, "CONOUT$", "w", stdout);
    freopen_s(&fp, "CONOUT$", "w", stderr);
    ShowWindow(GetConsoleWindow(), SW_SHOW);
    consoleInicializado = true;
}
*/

int APIENTRY wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    timeBeginPeriod(1);
    //InicializarConsole();

    hInst = hInstance;
    EnumWindows(EnumWindowsProc, NULL);

    std::thread monitor(MonitorarJanelaJogo);
    monitor.detach();

    
    WNDCLASSEXW wcex = { sizeof(WNDCLASSEX) };
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszClassName = szWindowClass;

    RegisterClassExW(&wcex);

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 500, 350, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd) return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    if (!RegisterRawInput(hWnd)) {
        MessageBox(hWnd, L"Falha ao registrar entrada bruta", L"Erro", MB_ICONERROR);
        return 1;
    }

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    timeEndPeriod(1);
    return (int)msg.wParam;
}

