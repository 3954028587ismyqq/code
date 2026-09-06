
#include <windows.h>
#include <winhttp.h>
#include <string>


std::string callDeepSeek(const std::string& prompt) {
	HINTERNET hSession = WinHttpOpen(L"C++ Agent", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, NULL, NULL, 0);
	if (!hSession) return "Session init failed";
	
	HINTERNET hConnect = WinHttpConnect(hSession, L"api.deepseek.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
	HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"POST", L"/v1/chat/completions", NULL, NULL, NULL, WINHTTP_FLAG_SECURE);
	
	// 构造JSON请求体
	std::string json = R"({"model":"deepseek-chat","messages":[{"role":"user","content":")" + prompt + R"("}]})";
	
	
	WinHttpAddRequestHeaders(hRequest, L"Content-Type: application/json", -1, WINHTTP_ADDREQ_FLAG_ADD);
	WinHttpAddRequestHeaders(hRequest, L"Authorization: Bearer YOUR_API_KEY", -1, WINHTTP_ADDREQ_FLAG_ADD);
	
	WinHttpSendRequest(hRequest, NULL, 0, (LPVOID)json.c_str(), json.size(), json.size(), 0);
	WinHttpReceiveResponse(hRequest, NULL);
	
	std::string response;
	DWORD size = 0;
	do {
		char buffer[4096];
		WinHttpReadData(hRequest, buffer, sizeof(buffer), &size);
		response.append(buffer, size);
	} while (size > 0);
	
	WinHttpCloseHandle(hRequest);
	WinHttpCloseHandle(hConnect);
	WinHttpCloseHandle(hSession);
	return response;
}

