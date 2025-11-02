#include <windows.h>
#include <fstream>
#include <ctime>

typedef int (WINAPI* MessageBoxW_t)(HWND, LPCWSTR, LPCWSTR, UINT);

static BYTE origBytes[5] = { 0 };
static void* trampoline = NULL;
static MessageBoxW_t TrueMessageBoxW = NULL;

bool CreateTrampoline(void* target, void* hook) {

	BYTE* p = (BYTE*)target;
	DWORD oldProtect;
	if (!VirtualProtect(target, 5, PAGE_EXECUTE_READWRITE, &oldProtect)) return false;

	memcpy(origBytes, p, 5);

	SIZE_T trampSize = 10;
	trampoline = VirtualAlloc(NULL, trampSize, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (!trampoline) {
		VirtualProtect(target, 5, oldProtect, &oldProtect);
		return false;
	}

	memcpy(trampoline, origBytes, 5);

	BYTE* tramp = (BYTE*)trampoline;
	tramp[5] = 0xE9;
	int relBack = (int)(((BYTE*)target + 5) - ((BYTE*)tramp + 10));
	*(int*)(tramp + 6) = relBack;

	int relToHook = (int)((BYTE*)hook - ((BYTE*)target + 5));
	p[0] = 0xE9;
	*(int*)(p + 1) = relToHook;

	VirtualProtect(target, 5, oldProtect, &oldProtect);

	TrueMessageBoxW = (MessageBoxW_t)trampoline;
	return true;

}

bool RemoveTrampoline(void* target) {

	BYTE* p = (BYTE*)target;
	DWORD oldProtect;
	if (!VirtualProtect(target, 5, PAGE_EXECUTE_READWRITE, &oldProtect)) return false;
	memcpy(p, origBytes, 5);
	VirtualProtect(target, 5, oldProtect, &oldProtect);

	if (trampoline) {
		VirtualFree(trampoline, 0, MEM_RELEASE);
		trampoline = NULL;
		TrueMessageBoxW = NULL;
	}

	return true;
}
int WINAPI MyMessageBoxW(HWND hWnd, LPCWSTR lpText, LPCWSTR lpCaption, UINT uType) {

	std::wofstream log("hook_log.txt", std::ios::app);
	time_t t = time(NULL);
	wchar_t timebuf[64];
	if (_wctime_s(timebuf, sizeof(timebuf) / sizeof(wchar_t), &t) == 0) {
	}
	else {
		wcscpy_s(timebuf, L"(time error)\n");
	}
	log << L"[HOOK]" << L"Original: " << (lpText ? lpText : L"(null)") << L"\n";
	log.close();

	if (TrueMessageBoxW) {
		return TrueMessageBoxW(hWnd, L"후킹: 실행 확인", lpCaption, uType);

	}
	else {
		return MessageBoxW(hWnd, L"후킹: 실행 확인", lpCaption, uType);
	}
}
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID) {
	switch (ul_reason_for_call) {
	case DLL_PROCESS_ATTACH: {
		HMODULE hUser = GetModuleHandleA("user32.dll");
		if (!hUser) break;
		void* pMsgW = (void*)GetProcAddress(hUser, "MessageBoxW");
		if (!pMsgW) break;

		CreateTrampoline(pMsgW, (void*)MyMessageBoxW);
		break;

	}
	case DLL_PROCESS_DETACH: {
		HMODULE hUser = GetModuleHandleA("user32.dll");
		if (hUser && trampoline) {
			void* pMsgW = (void*)GetProcAddress(hUser, "MessageBoxW");
			if (pMsgW) RemoveTrampoline(pMsgW);
		}
		break;
	}
	}
	return TRUE;
}