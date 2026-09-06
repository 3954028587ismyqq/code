#include <windows.h>
#include <wininet.h>
#include <iostream>
#include <string>


// 向TextDB发送更新/创建/删除请求
bool UpdateTextDB(const std::string& key, const std::string& value) {
	// 初始化WinINet环境
	HINTERNET hInternet = InternetOpenA("TextDB C++ Client", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	// 连接到TextDB服务器
	HINTERNET hConnect = InternetConnectA(hInternet, "textdb.online", INTERNET_DEFAULT_HTTPS_PORT,
	                                      NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
	HINTERNET hRequest = HttpOpenRequestA(hConnect, "POST", "/update", NULL, NULL,
	                                      NULL, INTERNET_FLAG_SECURE | INTERNET_FLAG_NO_CACHE_WRITE, 0);
	std::string postData = "key=" + key + "&value=" + value;
	const char* headers = "Content-Type: application/x-www-form-urlencoded\r\n";
	if (!HttpAddRequestHeadersA(hRequest, headers, -1L, HTTP_ADDREQ_FLAG_ADD)) {
		std::cerr << "添加请求头失败，错误码：" << GetLastError() << std::endl;
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}
	if (!HttpSendRequestA(hRequest, NULL, 0, (LPVOID)postData.c_str(), postData.size())) {
		std::cerr << "发送请求失败，错误码：" << GetLastError() << std::endl;
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}
	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnect);
	InternetCloseHandle(hInternet);
	return true;
}
std::string GetTextDB(const std::string& key) {
	HINTERNET hInternet = InternetOpenA("TextDB C++ Client", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	HINTERNET hConnect = InternetConnectA(hInternet, "textdb.online", INTERNET_DEFAULT_HTTPS_PORT,
	                                      NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
	std::string requestPath = "/" + key;
	HINTERNET hRequest = HttpOpenRequestA(hConnect, "GET", requestPath.c_str(), NULL, NULL,
	                                      NULL, INTERNET_FLAG_SECURE | INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if (!HttpSendRequestA(hRequest, NULL, 0, NULL, 0)) {
		std::cerr << "发送读取请求失败，错误码：" << GetLastError() << std::endl;
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return "";
	}
	char buffer[1024];
	DWORD readBytes = 0;
	std::string result;
	while (InternetReadFile(hRequest, buffer, sizeof(buffer), &readBytes) && readBytes > 0) {
		result.append(buffer, (size_t)readBytes);
	}
	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnect);
	InternetCloseHandle(hInternet);
	return result;
}

int main() {
	std::string myKey = "test_demo_001";
	std::string myValue = "hello world\ngoodbye world";
	UpdateTextDB(myKey, myValue);

	// 示例：读取刚才存储的数据
	std::string readResult = GetTextDB(myKey);
	std::cout << "读取到的内容：" << readResult << std::endl;

	return 0;
}

