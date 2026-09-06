#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0A0
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#define CPPHTTPLIB_MBEDTLS_SUPPORT
#include <httplib.h>
#include <iostream>

int main() {
	httplib::SSLClient cli("www.example.com", 443);
	// mbedTLS 通常需要显式设置 CA 证书路径，否则验证可能失败
	// cli.set_ca_cert_path("./cacert.pem"); 
	
	auto res = cli.Get("/");
	if (res) {
		std::cout << res->body << std::endl;
	}
	return 0;
}

