#include <windows.h>
#include <winhttp.h>
#include <string>
#include <stdexcept>
#include <cstdio>

#pragma comment(lib, "winhttp.lib")

// 带错误码返回的增强版HTTPS POST函数
std::string HttpPostJson(
						 const std::wstring& host,
						 WORD port,
						 bool isHttps,
						 const std::wstring& path,
						 const std::string& jsonBody) {
	HINTERNET hSession = NULL;
	HINTERNET hConnect = NULL;
	HINTERNET hRequest = NULL;
	
	hSession = WinHttpOpen(L"A WinHTTP Example/1.0",
						   WINHTTP_ACCESS_TYPE_NO_PROXY,
						   WINHTTP_NO_PROXY_NAME,
						   WINHTTP_NO_PROXY_BYPASS, 0);
	if (!hSession) {
		DWORD err = GetLastError();
		char errMsg[1024];
		sprintf(errMsg, "WinHttpOpen failed, 系统错误码: %lu", err);
		throw std::runtime_error(errMsg);
	}
	
	hConnect = WinHttpConnect(hSession, host.c_str(), port, 0);
	if (!hConnect) {
		DWORD err = GetLastError();
		WinHttpCloseHandle(hSession);
		char errMsg[1024];
		sprintf(errMsg, "WinHttpConnect failed, 系统错误码: %lu", err);
		throw std::runtime_error(errMsg);
	}
	
	// HTTPS场景自动添加WINHTTP_FLAG_SECURE标志开启SSL握手
	DWORD requestFlags = isHttps ? WINHTTP_FLAG_SECURE : 0;
	hRequest = WinHttpOpenRequest(hConnect, L"POST", path.c_str(),
								  NULL, WINHTTP_NO_REFERER,
								  WINHTTP_DEFAULT_ACCEPT_TYPES,
								  requestFlags);
	if (!hRequest) {
		DWORD err = GetLastError();
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		char errMsg[1024];
		sprintf(errMsg, "WinHttpOpenRequest failed, 系统错误码: %lu", err);
		throw std::runtime_error(errMsg);
	}
	
	const wchar_t* headers = L"Content-Type: application/json\r\n";
	if (!WinHttpAddRequestHeaders(hRequest, headers, -1, WINHTTP_ADDREQ_FLAG_ADD)) {
		DWORD err = GetLastError();
		WinHttpCloseHandle(hRequest);
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		char errMsg[1024];
		sprintf(errMsg, "添加请求头失败, 系统错误码: %lu", err);
		throw std::runtime_error(errMsg);
	}
	
	if (!WinHttpSendRequest(hRequest,
							WINHTTP_NO_ADDITIONAL_HEADERS, 0,
							(LPVOID)jsonBody.c_str(), jsonBody.size(),
							jsonBody.size(), 0)) {
		DWORD err = GetLastError();
		WinHttpCloseHandle(hRequest);
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		char errMsg[1024];
		sprintf(errMsg, "发送请求失败, 系统错误码: %lu", err);
		throw std::runtime_error(errMsg);
	}
	
	if (!WinHttpReceiveResponse(hRequest, NULL)) {
		DWORD err = GetLastError();
		WinHttpCloseHandle(hRequest);
		WinHttpCloseHandle(hConnect);
		WinHttpCloseHandle(hSession);
		char errMsg[1024];
		sprintf(errMsg, "接收响应失败, 系统错误码: %lu", err);
		throw std::runtime_error(errMsg);
	}
	
	std::string response;
	DWORD dwSize = 0;
	DWORD dwDownloaded = 0;
	do {
		dwSize = 0;
		if (!WinHttpQueryDataAvailable(hRequest, &dwSize)) {
			DWORD err = GetLastError();
			WinHttpCloseHandle(hRequest);
			WinHttpCloseHandle(hConnect);
			WinHttpCloseHandle(hSession);
			char errMsg[1024];
			sprintf(errMsg, "读取响应失败, 系统错误码: %lu", err);
			throw std::runtime_error(errMsg);
		}
		if (dwSize == 0) break;
		
		char* buffer = new char[dwSize + 1];
		ZeroMemory(buffer, dwSize + 1);
		if (!WinHttpReadData(hRequest, buffer, dwSize, &dwDownloaded)) {
			DWORD err = GetLastError();
			delete[] buffer;
			WinHttpCloseHandle(hRequest);
			WinHttpCloseHandle(hConnect);
			WinHttpCloseHandle(hSession);
			char errMsg[1024];
			sprintf(errMsg, "读取数据块失败, 系统错误码: %lu", err);
			throw std::runtime_error(errMsg);
		}
		buffer[dwDownloaded] = '\0';
		response.append(buffer, dwDownloaded);
		delete[] buffer;
	} while (dwSize > 0);
	
	WinHttpCloseHandle(hRequest);
	WinHttpCloseHandle(hConnect);
	WinHttpCloseHandle(hSession);
	
	return response;
}

int main() {
	try {
		std::string json = R"({"username":"test_1","password":"123456","is_admin":0})";
		// 填入正确的纯域名、HTTPS标准443端口、开启HTTPS标记、指定接口路径
		std::string response = HttpPostJson(L"jr1280881rz94.vicp.fun", 443, true, L"/api/admin/users", json);
		printf("接口返回结果: %s\n", response.c_str());
	} catch (const std::exception& e) {
		printf("运行错误: %s\n", e.what());
	}
	return 0;
}

