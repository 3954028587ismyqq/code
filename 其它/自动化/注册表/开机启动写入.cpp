#include <windows.h>
#include <tchar.h>


constexpr bool ALL_USER = 0;

int main() {
	HKEY hKey;
	char szPath[MAX_PATH] = "D:/1.exe";
	char szName[MAX_PATH] = "MyApp";

	// 打开注册表键
	if constexpr (ALL_USER) {
		RegOpenKeyEx(HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_WRITE, &hKey);
	} else {
		RegOpenKeyEx(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", 0, KEY_WRITE, &hKey);
	}
	// 写入注册表值
	RegSetValueEx(hKey, szName, 0, REG_SZ, (BYTE*)szPath, (_tcslen(szPath) + 1) * sizeof(TCHAR));
	RegCloseKey(hKey);
	return 0;
}

