#include <windows.h>
#include <wininet.h>
#include <iostream>
#include <string>


// 向TextDB发送更新/创建/删除请求
bool UpdateTextDB(const std::string& key, const std::string& value) {
	// 初始化WinINet环境
	HINTERNET hInternet = InternetOpenA("TextDB C++ Client", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	if (!hInternet) {
		std::cerr << "初始化网络环境失败，错误码：" << GetLastError() << std::endl;
		return false;
	}
	
	// 连接到TextDB服务器
	HINTERNET hConnect = InternetConnectA(hInternet, "textdb.online", INTERNET_DEFAULT_HTTPS_PORT,
		NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
	if (!hConnect) {
		std::cerr << "连接服务器失败，错误码：" << GetLastError() << std::endl;
		InternetCloseHandle(hInternet);
		return false;
	}
	
	// 创建HTTP请求
	HINTERNET hRequest = HttpOpenRequestA(hConnect, "POST", "/update", NULL, NULL,
		NULL, INTERNET_FLAG_SECURE | INTERNET_FLAG_NO_CACHE_WRITE, 0);
	if (!hRequest) {
		std::cerr << "创建请求失败，错误码：" << GetLastError() << std::endl;
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}
	
	// 构造application/x-www-form-urlencoded格式的请求体
	std::string postData = "key=" + key + "&value=" + value;
	// 添加请求头声明内容类型
	const char* headers = "Content-Type: application/x-www-form-urlencoded\r\n";
	if (!HttpAddRequestHeadersA(hRequest, headers, -1L, HTTP_ADDREQ_FLAG_ADD)) {
		std::cerr << "添加请求头失败，错误码：" << GetLastError() << std::endl;
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}
	
	// 发送请求
	if (!HttpSendRequestA(hRequest, NULL, 0, (LPVOID)postData.c_str(), postData.size())) {
		std::cerr << "发送请求失败，错误码：" << GetLastError() << std::endl;
		InternetCloseHandle(hRequest);
		InternetCloseHandle(hConnect);
		InternetCloseHandle(hInternet);
		return false;
	}
	
	// 资源释放
	InternetCloseHandle(hRequest);
	InternetCloseHandle(hConnect);
	InternetCloseHandle(hInternet);
	std::cout << "数据更新成功，Key为：" << key << std::endl;
	return true;
}

// 读取TextDB中对应Key的内容
std::string GetTextDB(const std::string& key) {
	HINTERNET hInternet = InternetOpenA("TextDB C++ Client", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	HINTERNET hConnect = InternetConnectA(hInternet, "textdb.online", INTERNET_DEFAULT_HTTPS_PORT,
		NULL, NULL, INTERNET_SERVICE_HTTP, 0, 0);
	std::string requestPath = "/" + key;
	HINTERNET hRequest = HttpOpenRequestA(hConnect, "GET", requestPath.c_str(), NULL, NULL,
		NULL, INTERNET_FLAG_SECURE | INTERNET_FLAG_NO_CACHE_WRITE, 0);
	HttpSendRequestA(hRequest, NULL, 0, NULL, 0);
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
	// 示例：存储数据
	std::string myKey = "test_demo_001";
	std::string myValue = "guojiaqi";
	UpdateTextDB(myKey, myValue);
	
	// 示例：读取刚才存储的数据
	std::string readResult = GetTextDB(myKey);
	std::cout << "读取到的内容：" << readResult << std::endl;
	
	return 0;
}

