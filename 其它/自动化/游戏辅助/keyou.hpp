#include <unordered_map>
#include <functional>
#include <Windows.h>
#define NULL_EVENT 0
using State = std::pair<size_t, size_t>;
using CallbackFunc = std::function<void(LPARAM)>;
namespace std {
	template <>
	struct hash<State> {
		size_t operator()(const State& p) const {
			auto h1 = hash<size_t>{}(p.first);
			auto h2 = hash<size_t>{}(p.second);
			return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
		}
	};
}

std::unordered_multimap<State, CallbackFunc> CallbackTable;
inline void addbind(const State& state, const CallbackFunc& func) {
	CallbackTable.emplace(state, func);
}

HHOOK g_keyboardHook = nullptr;
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode >= 0) {
		KBDLLHOOKSTRUCT* pKeyInfo = (KBDLLHOOKSTRUCT*)lParam;
		auto range = CallbackTable.equal_range(State{wParam, pKeyInfo->vkCode});
		for (auto it = range.first; it != range.second; ++it) {
			it->second(lParam);
		}
	}
	return CallNextHookEx(g_keyboardHook, nCode, wParam, lParam);
}


HHOOK g_mouseHook = nullptr;
LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
	if (nCode >= 0) {
		if (wParam == WM_LBUTTONDOWN || wParam == WM_LBUTTONUP ||
			wParam == WM_RBUTTONDOWN || wParam == WM_RBUTTONUP) {
			
		}
	}
	return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

inline void SendKey(WORD vk, DWORD flag, ULONG_PTR extraInfo = 0) {
	INPUT input = {0};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = vk;
	input.ki.dwFlags = flag;
	input.ki.dwExtraInfo = extraInfo;
	SendInput(1, &input, sizeof(INPUT));
}
inline void DownKey(WORD vk, ULONG_PTR extraInfo = 0) {
	SendKey(vk, 0, extraInfo);
}
inline void UpKey(WORD vk, ULONG_PTR extraInfo = 0) {
	SendKey(vk, KEYEVENTF_KEYUP, extraInfo);
}
inline void ClickKey(WORD vk, ULONG_PTR extraInfo = 0) {
	SendKey(vk, 0, extraInfo);
	SendKey(vk, KEYEVENTF_KEYUP, extraInfo);
}


inline void SendMouse(DWORD flag, ULONG_PTR extraInfo = 0) {
	INPUT input = {0};
	input.type = INPUT_MOUSE;
	input.mi.dwFlags = flag;
	input.mi.dwExtraInfo = extraInfo;
	SendInput(1, &input, sizeof(INPUT));
}
inline void SendMouse(DWORD flag, POINT pos, ULONG_PTR extraInfo = 0) {
	INPUT input = {0};
	input.type = INPUT_MOUSE;
	input.mi.dx = pos.x;
	input.mi.dy = pos.y;
	input.mi.dwFlags = flag;
	input.mi.dwExtraInfo = extraInfo;
	SendInput(1, &input, sizeof(INPUT));
}


inline void init() {
	g_keyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, KeyboardProc, NULL, 0);
	g_mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, NULL, 0);
}

inline void uninstall() {
	if (g_keyboardHook) UnhookWindowsHookEx(g_keyboardHook);
	if (g_mouseHook) UnhookWindowsHookEx(g_mouseHook);
	g_keyboardHook = nullptr;
	g_mouseHook = nullptr;
}
