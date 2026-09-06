#include <iostream>
#include <string>
#include "httplib.h"

int main() {
	// 1. 创建客户端对象 (对应 fetch 的目标域名)
	httplib::Client cli("http://localhost:8080"); // 替换为你的 API 基础 URL

	// 2. 准备 JSON 数据 (对应 body: JSON.stringify(...))
	std::string json_body = R"({
	"title": "Hello World",
	"content": "This is a test post.",
	"category": "Tech"
	})";

	// 3. 设置 Headers (对应 headers: { 'Content-Type': 'application/json' })
	httplib::Headers headers = {
		{ "Content-Type", "application/json" }
	};

	// 4. 发送 POST 请求 (对应 fetch(..., { method: 'POST', ... }))
	auto res = cli.Post("/api/posts", headers, json_body, "application/json");

	// 5. 处理响应 (对应 res.ok 和 res.json())
	if (res && res->status == 200) {
		std::cout << "Status: " << res->status << std::endl;
		std::cout << "Response Body: " << res->body << std::endl;

		// 注意：C++ 标准库没有内置 JSON 解析器。
		// 如果需要解析返回的 JSON，需结合 nlohmann/json 或 rapidjson 等库。
	} else {
		std::cerr << "Request failed. Status: "
		          << (res ? std::to_string(res->status) : "Connection Error")
		          << std::endl;
	}

	return 0;
}

