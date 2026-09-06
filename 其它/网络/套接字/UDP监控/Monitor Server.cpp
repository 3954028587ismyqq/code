
#include <winsock2.h>
#include <iostream>
#pragma comment(lib, "ws2_32.lib")

int main() {
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		std::cerr << "WSAStartup failed!" << std::endl;
		return 1;
	}

	SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
	if (serverSocket == INVALID_SOCKET) {
		std::cerr << "Socket creation failed!" << std::endl;
		WSACleanup();
		return 1;
	}

	sockaddr_in serverAddr;
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(6699);
	serverAddr.sin_addr.s_addr = INADDR_ANY;

	if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
		std::cerr << "Bind failed!" << std::endl;
		closesocket(serverSocket);
		WSACleanup();
		return 1;
	}

	sockaddr_in clientAddr;
	int clientAddrLen = sizeof(clientAddr);
	char buffer[1024];

	printf("\033[32m");
	while (true) {
		memset(buffer, 0, sizeof(buffer));
		int len = recvfrom(serverSocket, buffer, sizeof(buffer), 0, (sockaddr*)&clientAddr, &clientAddrLen);
		if (len > 0) {
			printf("%c", (buffer[9] != '\n' && buffer[9] != ' ' ? buffer[9] + 'a' - 'A' : buffer[9]));
//			std::cout << "Received from " << inet_ntoa(clientAddr.sin_addr) << ": " << buffer << std::endl;
		}
	}

	closesocket(serverSocket);
	WSACleanup();
	return 0;
}

