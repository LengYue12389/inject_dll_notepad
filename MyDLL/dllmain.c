#include <windows.h>
#include "detours.h"  
#include <stdio.h>

#pragma comment(lib, "detours.lib")


static BOOL(WINAPI* TrueWriteFile)(
    HANDLE hFile,
    LPCVOID lpBuffer,
    DWORD nNumberOfBytesToWrite,
    LPDWORD lpNumberOfBytesWritten,
    LPOVERLAPPED lpOverlapped
    ) = NULL;


BOOL WINAPI Mine_WriteFile(
    HANDLE hFile,
    LPCVOID lpBuffer,
    DWORD nNumberOfBytesToWrite,
    LPDWORD lpNumberOfBytesWritten,
    LPOVERLAPPED lpOverlapped
) {
    //return TrueWriteFile(hFile, lpBuffer, nNumberOfBytesToWrite, lpNumberOfBytesWritten, lpOverlapped);
    return TRUE;
}

// 3. 安装 Hook 函数
void InstallHook() {
    LONG err;
    TrueWriteFile = WriteFile;
    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());
    err = DetourAttach(&(PVOID)TrueWriteFile, Mine_WriteFile);
    err = DetourTransactionCommit();

    if (err == NO_ERROR) {
        OutputDebugStringA("[Hook] WriteFile Hook success\n");
    }
    else {
        OutputDebugStringA("[Hook] WriteFile Hook failed\n");
    }
}

// 4. 卸载 Hook 函数
void RemoveHook() {
    LONG err;
    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());
    err = DetourDetach(&(PVOID)TrueWriteFile, Mine_WriteFile);

    err = DetourTransactionCommit();

    if (err == NO_ERROR) {
        OutputDebugStringA("[Hook] Hook uninstall\n");
    }
}


BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        // 进程加载 DLL 时安装 Hook
        InstallHook();
        break;
    case DLL_PROCESS_DETACH:
        // 进程卸载 DLL 时移除 Hook
        RemoveHook();
        break;

    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
        break;
    }
    return TRUE;
}