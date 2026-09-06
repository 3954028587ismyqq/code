#include <windows.h>
#include <shobjidl.h> // 包含 ITaskbarList 的定义
using namespace std;

#pragma comment(lib, "Shell32.lib")


BOOL ShowInTaskbar(HWND hWnd, BOOL bShow) {
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	ITaskbarList* pTaskbarList;
	hr = CoCreateInstance(CLSID_TaskbarList, NULL, CLSCTX_INPROC_SERVER, IID_ITaskbarList, (void**)&pTaskbarList);
	if (SUCCEEDED(hr)) {
		pTaskbarList->HrInit();
		if (bShow)
			pTaskbarList->AddTab(hWnd);
		else
			pTaskbarList->DeleteTab(hWnd);
		pTaskbarList->Release();
		return TRUE;
	}
	return FALSE;
}

int main() {
	HWND hWnd = (HWND)0x5e0868;
	ShowInTaskbar(hWnd, false);
	return 0;
}

