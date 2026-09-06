#include <Windows.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>
#include <iostream>
#include <vector>
#include <string>
#include <comdef.h> // 用于 _com_error

#pragma comment(lib, "ole32.lib")

// 辅助函数：将 HRESULT 转换为可读字符串
std::string HResultToString(HRESULT hr) {
	_com_error err(hr);
	return std::string("HR: ") + std::to_string(hr) + " - " + (err.ErrorMessage() ? err.ErrorMessage() : "Unknown");
}

std::wstring GetProcessName(DWORD pid) {
	if (pid == 0) return L"System Idle";
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
	if (hProcess == NULL) return L"Access Denied / Invalid PID";
	
	wchar_t path[MAX_PATH] = {};
	DWORD size = MAX_PATH;
	if (QueryFullProcessImageNameW(hProcess, 0, path, &size)) {
		CloseHandle(hProcess);
		std::wstring fullPath(path);
		size_t pos = fullPath.find_last_of(L"\\/");
		return (pos != std::wstring::npos) ? fullPath.substr(pos + 1) : fullPath;
	}
	CloseHandle(hProcess);
	return L"Unknown Process";
}

struct SessionInfo {
	std::wstring name;
	DWORD pid = 0;
	float volume = 0.0f;
	BOOL mute = FALSE;
	ISimpleAudioVolume* pSimpleVolume = nullptr;
};

// 注意：调用此函数前，确保 COM 已初始化
std::vector<SessionInfo> EnumerateAudioSessions() {
	std::vector<SessionInfo> sessions;
	HRESULT hr;
	
	// 1. 创建设备枚举器
	IMMDeviceEnumerator* pEnumerator = nullptr;
	hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL,
						  __uuidof(IMMDeviceEnumerator), (void**)&pEnumerator);
	if (FAILED(hr)) {
		std::wcout << L"[Error] Failed to create device enumerator: " << HResultToString(hr).c_str() << std::endl;
		return sessions;
	}
	
	// 2. 获取默认渲染设备
	IMMDevice* pDevice = nullptr;
	hr = pEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &pDevice);
	if (FAILED(hr)) {
		std::wcout << L"[Error] Failed to get default endpoint: " << HResultToString(hr).c_str() << std::endl;
		pEnumerator->Release();
		return sessions;
	}
	
	// 3. 激活会话管理器
	IAudioSessionManager2* pSessionManager = nullptr;
	hr = pDevice->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, NULL,
						   (void**)&pSessionManager);
	if (FAILED(hr)) {
		std::wcout << L"[Error] Failed to activate session manager: " << HResultToString(hr).c_str() << std::endl;
		pDevice->Release();
		pEnumerator->Release();
		return sessions;
	}
	
	// 4. 获取会话枚举器
	IAudioSessionEnumerator* pSessionEnum = nullptr;
	hr = pSessionManager->GetSessionEnumerator(&pSessionEnum);
	if (FAILED(hr)) {
		std::wcout << L"[Error] Failed to get session enumerator: " << HResultToString(hr).c_str() << std::endl;
		pSessionManager->Release();
		pDevice->Release();
		pEnumerator->Release();
		return sessions;
	}
	
	// 5. 获取会话数量
	int sessionCount = 0;
	hr = pSessionEnum->GetCount(&sessionCount);
	if (FAILED(hr)) {
		std::wcout << L"[Error] Failed to get session count: " << HResultToString(hr).c_str() << std::endl;
	} else {
		std::wcout << L"[Info] Found " << sessionCount << L" audio sessions." << std::endl;
	}
	
	// 6. 遍历每个会话
	for (int i = 0; i < sessionCount; i++) {
		IAudioSessionControl* pSessionControl = nullptr;
		hr = pSessionEnum->GetSession(i, &pSessionControl);
		if (FAILED(hr)) {
			std::wcout << L"[Warn] Failed to get session " << i << std::endl;
			continue;
		}
		
		// 获取会话控制2
		IAudioSessionControl2* pSessionControl2 = nullptr;
		hr = pSessionControl->QueryInterface(__uuidof(IAudioSessionControl2), (void**)&pSessionControl2);
		if (FAILED(hr)) {
			pSessionControl->Release();
			continue;
		}
		
		// 获取进程ID
		DWORD pid = 0;
		hr = pSessionControl2->GetProcessId(&pid);
		if (FAILED(hr)) {
			pSessionControl2->Release();
			pSessionControl->Release();
			continue;
		}
		
		// 获取简易音量控制接口
		ISimpleAudioVolume* pSimpleVolume = nullptr;
		hr = pSessionControl->QueryInterface(__uuidof(ISimpleAudioVolume), (void**)&pSimpleVolume);
		if (FAILED(hr)) {
			// 某些系统会话可能不支持 ISimpleAudioVolume
			pSessionControl2->Release();
			pSessionControl->Release();
			continue;
		}
		
		// 获取当前音量和静音状态
		float volume = 0.0f;
		BOOL mute = FALSE;
		pSimpleVolume->GetMasterVolume(&volume);
		pSimpleVolume->GetMute(&mute);
		
		SessionInfo info;
		info.name = GetProcessName(pid);
		info.pid = pid;
		info.volume = volume;
		info.mute = mute;
		info.pSimpleVolume = pSimpleVolume; 
		sessions.push_back(info);
		
		pSessionControl2->Release();
		pSessionControl->Release();
	}
	
	pSessionEnum->Release();
	pSessionManager->Release();
	pDevice->Release();
	pEnumerator->Release();
	
	return sessions;
}

bool SetSessionVolume(ISimpleAudioVolume* pVolume, float volume) {
	if (pVolume == nullptr) return false;
	HRESULT hr = pVolume->SetMasterVolume(volume, NULL);
	return SUCCEEDED(hr);
}

int main() {
	// 重要：在主线程初始化 COM
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	if (FAILED(hr)) {
		std::wcout << L"Failed to initialize COM: " << HResultToString(hr).c_str() << std::endl;
		return 1;
	}
	
	auto sessions = EnumerateAudioSessions();
	
	if (sessions.empty()) {
		std::wcout << L"No active audio sessions found or all were skipped." << std::endl;
		std::wcout << L"Tip: Make sure some applications are playing audio or have recently played audio." << std::endl;
	} else {
		std::wcout << L"========== Volume Mixer Sessions ==========" << std::endl;
		for (size_t i = 0; i < sessions.size(); i++) {
			std::wcout << L"[" << i << L"] "
			<< L"Process: " << sessions[i].name
			<< L" | PID: " << sessions[i].pid
			<< L" | Vol: " << (int)(sessions[i].volume * 100) << L"%"
			<< L" | Mute: " << (sessions[i].mute ? L"Yes" : L"No")
			<< std::endl;
		}
		
		// 示例：将所有会话音量设置为 50%
		std::wcout << L"\nSetting all volumes to 50%..." << std::endl;
		for (auto& session : sessions) {
			SetSessionVolume(session.pSimpleVolume, 0.5f);
		}
	}
	
	// 释放资源
	for (auto& session : sessions) {
		if (session.pSimpleVolume) session.pSimpleVolume->Release();
	}
	
	CoUninitialize();
	
	std::wcout << L"\nPress Enter to exit...";
	std::cin.get();
	return 0;
}

