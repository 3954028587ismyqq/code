
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

class TcpClient {
public:
	TcpClient(const std::string& server_ip, uint16_t server_port)
	: _server_ip(server_ip), _server_port(server_port), _is_connected(false) {}
	~TcpClient() { Disconnect(); }

	bool Connect() {
		WSADATA wsaData;
		if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
			std::cerr << "WSAStartup failed!" << std::endl;
			return false;
		}

		_client_fd = socket(AF_INET, SOCK_STREAM, 0);
		if (_client_fd == INVALID_SOCKET) {
			std::cerr << "Socket creation failed!" << std::endl;
			WSACleanup();
			return false;
		}

		sockaddr_in server_addr;
		server_addr.sin_family = AF_INET;
		server_addr.sin_port = htons(_server_port);
		inet_pton(AF_INET, _server_ip.c_str(), &server_addr.sin_addr);

		if (connect(_client_fd, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
			std::cerr << "Connection failed!" << std::endl;
			closesocket(_client_fd);
			WSACleanup();
			return false;
		}

		_is_connected = true;
		std::cout << "Connected to server " << _server_ip << ":" << _server_port << std::endl;
		return true;
	}

	bool SendData(const std::string& message) {
		if (!_is_connected) return false;

		int bytes_sent = send(_client_fd, message.c_str(), message.length(), 0);
		if (bytes_sent == SOCKET_ERROR) {
			std::cerr << "Send failed!" << std::endl;
			return false;
		}
		return true;
	}

	std::string ReceiveData() {
		if (!_is_connected) return "";

		char buffer[1024] = {0};
		int bytes_received = recv(_client_fd, buffer, sizeof(buffer) - 1, 0);
		if (bytes_received > 0) {
			return std::string(buffer, bytes_received);
		}
		return "";
	}

	void Disconnect() {
		if (_is_connected) {
			closesocket(_client_fd);
			WSACleanup();
			_is_connected = false;
		}
	}

private:
	SOCKET _client_fd;
	std::string _server_ip;
	uint16_t _server_port;
	bool _is_connected;
};

int main() {
	TcpClient client("192.168.50.44", 8080);
	if (client.Connect()) {
		// 发送消息到服务器
		client.SendData("\033[32mHello TCP!\033[0m");

		// 接收服务器响应
		std::string response = client.ReceiveData();
		if (!response.empty()) {
			std::cout << "Received from server: " << response << std::endl;
		}

		// 保持连接一段时间便于测试
		getchar();
		client.Disconnect();
	}
	return 0;
}

