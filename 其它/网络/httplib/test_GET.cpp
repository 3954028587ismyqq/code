#define CPPHTTPLIB_MBEDTLS_SUPPORT
#define _WIN32_WINNT 0x0A00 // Windows 10/11
#include "httplib.h"
#include <iostream>
#include <string>
using namespace std;


int main() {
	httplib::Client cli("https://api.shanhe.kim");
	
	// 发送 GET 请求
	auto res = cli.Get("/API/天气.php?city=成都");
	if (res && res->status == 200) {
		std::cout << res->body << std::endl;
	} else {
		std::cout << "Request failed" << std::endl;
	}
	return 0;
}

