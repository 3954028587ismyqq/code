
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")

#define SERVER_PORT 6699
#define BUFFER_SIZE 1024

int main() {
	WSADATA wsaData;
	SOCKET clientSocket;
	struct sockaddr_in serverAddr;
	char sendBuffer[BUFFER_SIZE];
	char recvBuffer[BUFFER_SIZE];
	int serverAddrLen = sizeof(serverAddr);
	
	// 初始化Winsock
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		printf("WSAStartup failed\n");
		return 1;
	}
	
	// 创建UDP套接字
	clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
	if (clientSocket == INVALID_SOCKET) {
		printf("Socket creation failed\n");
		WSACleanup();
		return 1;
	}
	
	// 设置服务器地址
	memset(&serverAddr, 0, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_port = htons(SERVER_PORT);
	serverAddr.sin_addr.s_addr = inet_addr("11"); // 默认连接本地服务器
	
	printf("UDP Client started. Enter message to send (type 'quit' to exit):\n");
	
	while (1) {
		printf("Message: ");
		fgets(sendBuffer, BUFFER_SIZE, stdin);
		sendBuffer[strcspn(sendBuffer, "\n")] = 0; // 移除换行符
		
		if (strcmp(sendBuffer, "quit") == 0) {
			break;
		}
		
		// 发送数据到服务器
		int sendResult = sendto(clientSocket, sendBuffer, strlen(sendBuffer), 0,
			(struct sockaddr*)&serverAddr, sizeof(serverAddr));
		if (sendResult == SOCKET_ERROR) {
			printf("Send failed\n");
			continue;
		}
		
		// 接收服务器响应
		int recvResult = recvfrom(clientSocket, recvBuffer, BUFFER_SIZE, 0,
			(struct sockaddr*)&serverAddr, &serverAddrLen);
		if (recvResult == SOCKET_ERROR) {
			printf("Receive failed\n");
		} else {
			recvBuffer[recvResult] = '\0';
			printf("Server response: %s\n", recvBuffer);
		}
	}
	
	// 清理资源
	closesocket(clientSocket);
	WSACleanup();
	printf("Client closed\n");
	return 0;
}

