#include <unordered_map>
#include <iostream>
#include <deque>
using namespace std;


int k;
deque<pair<int, int>> p; // 双端队列
unordered_map<int, bool> vis; // 哈希表 
int main() {
	cin >> k;
	p.push_front({1, 1}); // 插入(余数1, 代价1)
	while (p.size()) { // 01bfs
		auto& [x, y] = p.front(); // 弹出
		p.pop_front();
		if (vis[x]) continue; // 边界条件
		vis[x] = true; // 标记为已访问 
		if (!x) {  // 
			cout << y << endl; // 输出
			break;
		}
		p.push_front({x * 10 % k, y}); // 0边权
		p.push_back({(x + 1) % k, y + 1}); // 1边权
	}
	return 0;
}

