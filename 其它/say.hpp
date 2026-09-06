// -lole32 -loleaut32
#include <windows.h>
#include <sapi.h>
#include <string>
#include <iostream>
#include <comdef.h>

// 手动声明缺失的 GUID（MinGW 可能未定义）
const GUID CLSID_SpVoice = {0x96749377, 0x3391, 0x11D2, {0x9E, 0xE3, 0x00, 0xC0, 0x4F, 0x79, 0x73, 0x96}};
const GUID IID_ISpVoice = {0x6C44DF74, 0x72B9, 0x4992, {0xA1, 0xEC, 0xEF, 0x99, 0x6E, 0x04, 0x22, 0xD4}};

std::wstring utf8_to_utf16(const std::string& utf8) {
	if (utf8.empty()) return L"";
	int size_needed = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), (int)utf8.size(), NULL, 0);
	std::wstring utf16(size_needed, 0);
	MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), (int)utf8.size(), &utf16[0], size_needed);
	return utf16;
}


void say(const wchar_t* text) {
	// 初始化COM库
	HRESULT comInitResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	if (FAILED(comInitResult)) {
		std::cerr << "COM初始化失败: 0x" << std::hex << comInitResult << std::endl;
		return;
	}

	ISpVoice* pVoice = nullptr;
	HRESULT hr = CoCreateInstance(
		CLSID_SpVoice,
		nullptr,
		CLSCTX_ALL,
		IID_ISpVoice,
		(void**)&pVoice
		);
	if (SUCCEEDED(hr) && pVoice != nullptr) {
		hr = pVoice->Speak(text, SPF_ASYNC | SPF_IS_NOT_XML, nullptr);
		if (SUCCEEDED(hr)) {
			pVoice->WaitUntilDone(INFINITE);
		} else {
			_com_error err(hr);
			std::cerr << "朗读失败: " << err.ErrorMessage() << std::endl;
		}
		pVoice->Release();
		pVoice = nullptr;
	} else {
		_com_error err(hr);
		std::cerr << "无法创建语音实例: " << err.ErrorMessage() << std::endl;
	}

	CoUninitialize();
}
void say(std::wstring text) {
	say(text.c_str());
}
void say(std::string text) {
	say(utf8_to_utf16(text));
}
