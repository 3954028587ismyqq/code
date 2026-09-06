
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <vector>
#include <string>
#pragma comment(lib, "ws2_32.lib")

class TcpServer {
public:
	TcpServer(uint16_t port) : _listen_port(port), _is_running(false) {}
	~TcpServer() { Stop(); }
	
	bool Init() {
		WSADATA wsaData;
		if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
			std::cerr << "WSAStartup failed!" << std::endl;
			return false;
		}
		
		_listen_fd = socket(AF_INET, SOCK_STREAM, 0);
		if (_listen_fd == INVALID_SOCKET) {
			std::cerr << "Socket creation failed!" << std::endl;
			WSACleanup();
			return false;
		}
		
		// 设置套接字选项，允许地址重用
		int opt = 1;
		if (setsockopt(_listen_fd, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt)) == SOCKET_ERROR) {
			std::cerr << "Set socket options failed!" << std::endl;
		}
		
		sockaddr_in server_addr;
		server_addr.sin_family = AF_INET;
		server_addr.sin_addr.s_addr = INADDR_ANY;
		server_addr.sin_port = htons(_listen_port);
		
		if (bind(_listen_fd, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
			std::cerr << "Bind failed!" << std::endl;
			closesocket(_listen_fd);
			WSACleanup();
			return false;
		}
		
		if (listen(_listen_fd, SOMAXCONN) == SOCKET_ERROR) {
			std::cerr << "Listen failed!" << std::endl;
			closesocket(_listen_fd);
			WSACleanup();
			return false;
		}
		
		_is_running = true;
		std::cout << "Server initialized on port " << _listen_port << std::endl;
		return true;
	}
	
	void HandleClient(SOCKET client_sock, sockaddr_in client_addr) {
		std::string client_ip = inet_ntoa(client_addr.sin_addr);
		std::cout << "Client connected: " << client_ip << ":" << ntohs(client_addr.sin_port) << std::endl;
		
		char buffer[1024];
		while (_is_running) {
			memset(buffer, 0, sizeof(buffer));
			int bytes_received = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
			
			if (bytes_received > 0) {
				std::string message(buffer, bytes_received);
				std::cout << "Received from " << client_ip << ": " << message << std::endl;
				
				// Echo message back to client
				std::string response = "Echo: " + message;
				send(client_sock, response.c_str(), response.length(), 0);
			} else if (bytes_received == 0) {
				std::cout << "Client " << client_ip << " disconnected" << std::endl;
				break;
			} else {
				std::cerr << "Receive failed from client " << client_ip << std::endl;
				break;
			}
		}
		
		closesocket(client_sock);
	}
	
	void Start() {
		std::cout << "Server started, waiting for connections..." << std::endl;
		while (_is_running) {
			sockaddr_in client_addr;
			int client_len = sizeof(client_addr);
			SOCKET client_sock = accept(_listen_fd, (sockaddr*)&client_addr, &client_len);
			
			if (client_sock != INVALID_SOCKET) {
				// 为每个客户端创建新线程处理
				std::thread client_thread(&TcpServer::HandleClient, this, client_sock, client_addr);
				client_thread.detach();
			} else {
				if (_is_running) {
					std::cerr << "Accept failed!" << std::endl;
				}
				break;
			}
		}
	}
	
	void Stop() {
		if (_is_running) {
			_is_running = false;
			closesocket(_listen_fd);
			WSACleanup();
			std::cout << "Server stopped" << std::endl;
		}
	}
	
private:
	SOCKET _listen_fd;
	uint16_t _listen_port;
	bool _is_running;
};

int main() {
	TcpServer server(8080);
	if (server.Init()) {
		std::cout << "TCP Server is running on port 8080" << std::endl;
		std::cout << "Press Ctrl+C to stop the server" << std::endl;
		server.Start();
	}
	return 0;
}

