#include "pch.h"
#include <windows.h>
#include <iostream>

extern "C" void CodeCave();
extern "C" void MoveData(INT64* ID);

bool Hook(void* toHook, void* ourFunct, int len) {
    if (len < 14) {
        return false;
    }

    DWORD curProtection;
    VirtualProtect(toHook, len, PAGE_EXECUTE_READWRITE, &curProtection);
    memset(toHook, 0x90, len);

    *(BYTE*)((INT64)toHook) = 0xFF;
    *(BYTE*)((INT64)toHook + 1) = 0x25;
    *(BYTE*)((INT64)toHook + 2) = 0x00;
    *(BYTE*)((INT64)toHook + 3) = 0x00;
    *(BYTE*)((INT64)toHook + 4) = 0x00;
    *(BYTE*)((INT64)toHook + 5) = 0x00;
    *(INT64*)((INT64)toHook + 6) = (INT64)ourFunct;

    DWORD temp;
    VirtualProtect(toHook, len, curProtection, &temp);

    return true;
}

void CreateConsole()
{
    if (!AllocConsole())
    {
        return;
    }
    FILE* fDummy;
    freopen_s(&fDummy, "CONOUT$", "w", stdout);
    freopen_s(&fDummy, "CONOUT$", "w", stderr);
    freopen_s(&fDummy, "CONIN$", "r", stdin);
    std::cout.clear();
    std::clog.clear();
    std::cerr.clear();
    std::cin.clear();

}

void Detach(void* toHook, int len)
{
    DWORD curProtection;
    VirtualProtect(toHook, len, PAGE_EXECUTE_READWRITE, &curProtection);

    unsigned char Restoration[] = {}; // Bytes that overwritten by hook

    for (int i = 0; i < len; i++)
    {
        *(BYTE*)((INT64)toHook + i) = Restoration[i];
    }

    DWORD temp;
    VirtualProtect(toHook, len, curProtection, &temp);
}

DWORD WINAPI MainThread(LPVOID param)
{
    int HookLength = 14;
    INT64 ReceivedAddress = 0x0 //Hook address;
    INT64 PacketID = NULL;

    CreateConsole();
    Hook((void*)ReceivedAddress, CodeCave, HookLength);
    std::cout << "DLL Attached successfully" << std::endl;

    while (true)
    {
        Sleep(100);
        if (GetAsyncKeyState(VK_NUMPAD7))
        {
            while (true)
            {
                Sleep(10);
                MoveData(&PacketID);
                std::cout << "Packet ID = " << PacketID << std::endl;
                if (GetAsyncKeyState(VK_NUMPAD8))
                {
                    break;
                }

                if (GetAsyncKeyState(VK_NUMPAD9))
                {
                    break;
                }
            }
        }

        if (GetAsyncKeyState(VK_NUMPAD9))
        {
            break;
        }
    }

    FreeConsole();
    Detach((void*)ReceivedAddress, HookLength);
    Sleep(10);
    FreeLibraryAndExitThread((HMODULE)param, 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  dwReason,
    LPVOID lpReserved
)
{
    switch (dwReason)
    {
        case DLL_PROCESS_ATTACH:
            CreateThread(0, 0, MainThread, hModule, 0, 0);
        case DLL_THREAD_ATTACH:
        case DLL_THREAD_DETACH:
        case DLL_PROCESS_DETACH:
            break;
    }

    return TRUE;
}

