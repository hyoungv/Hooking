#include <windows.h>
#include <stdio.h>

int main()
{
    STARTUPINFOA si = { 0 };
    PROCESS_INFORMATION pi = { 0 };
    si.cb = sizeof(si);

    CHAR target[] = "TargetApp.exe";
    CHAR dllPath[MAX_PATH] = { 0 };
    if (!GetFullPathNameA("HookDll.dll", MAX_PATH, dllPath, NULL)) {
        MessageBoxA(NULL, "GetFullPathNameA failed", "Injector", MB_OK);
        return 1;
    }

    if (!CreateProcessA(NULL, target, NULL, NULL, FALSE, CREATE_SUSPENDED, NULL, NULL, &si, &pi))
    {
        MessageBoxA(NULL, "Failed to create target process (CreateProcessA)", "Injector", MB_OK);
        return 1;
    }

    LPVOID remoteMem = VirtualAllocEx(pi.hProcess, NULL, strlen(dllPath) + 1, MEM_COMMIT, PAGE_READWRITE);
    if (!remoteMem)
    {
        MessageBoxA(NULL, "VirtualAllocEx failed", "Injector", MB_OK);
        TerminateProcess(pi.hProcess, 1);
        return 1;
    }

    if (!WriteProcessMemory(pi.hProcess, remoteMem, dllPath, strlen(dllPath) + 1, NULL))
    {
        MessageBoxA(NULL, "WriteProcessMemory failed", "Injector", MB_OK);
        TerminateProcess(pi.hProcess, 1);
        return 1;
    }

    HMODULE hKernel = GetModuleHandleA("kernel32.dll");
    LPVOID pLoadLib = (LPVOID)GetProcAddress(hKernel, "LoadLibraryA");
    HANDLE hThread = CreateRemoteThread(pi.hProcess, NULL, 0, (LPTHREAD_START_ROUTINE)pLoadLib, remoteMem, 0, NULL);
    if (!hThread)
    {
        MessageBoxA(NULL, "CreateRemoteThread failed", "Injector", MB_OK);
        TerminateProcess(pi.hProcess, 1);
        return 1;
    }

    WaitForSingleObject(hThread, INFINITE);
    CloseHandle(hThread);
    VirtualFreeEx(pi.hProcess, remoteMem, 0, MEM_RELEASE);

    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    return 0;
}
