#include <windows.h>
#include <stdio.h>


DWORD getProcessId(const wchar_t* processName) {
	HWND hwnd = FindWindow(processName, NULL);
	DWORD pid = 0;
	GetWindowThreadProcessId(hwnd, &pid);
	return pid;
}

int main() {
	DWORD pid = getProcessId(L"Notepad");
	printf("PID: %d\n", pid);

	const wchar_t* dllPath = L"C:\\Users\\PC\\MyProject\\my_demo\\C_demo\\Injector\\x64\\Debug\\MyDLL.dll";
	const SIZE_T sizePath = (wcslen(dllPath) + 1) * sizeof(wchar_t);

	HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
	void* pRam = VirtualAllocEx(hProcess, NULL, sizePath, MEM_COMMIT, PAGE_READWRITE);

	WriteProcessMemory(hProcess, pRam, (void*)dllPath, sizePath, NULL);

	HMODULE hKernel32 = GetModuleHandle(L"kernel32.dll");
	LPTHREAD_START_ROUTINE pLoadLibrary = (LPTHREAD_START_ROUTINE)GetProcAddress(hKernel32, "LoadLibraryW");
	HANDLE hThread = CreateRemoteThread(hProcess, NULL, 0, pLoadLibrary, pRam, 0, NULL);

	printf("Remote thread created. handel --> %d\n", hThread);
	CloseHandle(hProcess);
	return 0;
}