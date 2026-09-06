#include <unordered_map>
#include <iostream>
#include <cstring>
#include <vector>
#include <queue>
using namespace std;


int n, m; // 点数，边数
deque<int> q; // spfa核心列队
int cont[50]; // 更新次数(检查套利)
double val[50]; // 当前钱币数
bool in_queue[50]; // 是否在列队里
unordered_map<string, int> mp; // 钱币单位和序号的映射
vector<pair<int, double>> g[50]; // 邻接表
int main() {
	int cnt = 0; // 统计次数
	while (++cnt) { // 主循环
		// 初始化
		memset(val, 0, sizeof(val));
		memset(cont, 0, sizeof(cont));
		memset(in_queue, 0, sizeof(in_queue));
		q.clear();
		mp.clear();
		cin >> n;
		if (n == 0) break;
		for (int i = 1; i <= n; i++) {
			string s;
			cin >> s;
			mp[s] = i; // 创映射
			g[0].push_back({i, 1}); // 建立超根0
			g[i].clear(); // 清除邻接表
		}
		cin >> m;
		for (int i = 1; i <= m; i++) {
			string u, v;
			double w;
			cin >> u >> w >> v;
			// 向邻接表内储存边信息
			g[mp[u]].push_back({mp[v], w});
		}
		// 从超根开始
		q.push_back(0);
		in_queue[0] = 1; // 设为已访问
		val[0] = 10000; // 初始钱币,设为10000为了避免精度问题
		while (!q.empty()) {
			int u = q.front();
			q.pop_front();
			in_queue[u] = 0; // 已经移出队列
			for (auto[v, w] : g[u]) {
				// 如果有更优兑换路线
				if (val[u] * w > val[v]) {
//					printf("%.2f   ==%.2f==>>   %.2f\n", val[u], w, val[v]);
					// 更新路线
					val[v] = val[u] * w;
					if (!in_queue[v]) {
						q.push_back(v);
						in_queue[v] = 1;
					}
					// 检查负环(套利)
					cont[v]++;
					if (cont[v] > n) {
						cont[0] = 1;
						break;
					}
				}
			}
		}
		// 输出结果
		if (cont[0]) {
			printf("Case %d: Yes\n", cnt);
		} else {
			printf("Case %d: No\n", cnt);
		}
	}
	return 0;
}
/*
3
USDollar
BritishPound
FrenchFranc
3
USDollar 0.5 BritishPound
BritishPound 10.0 FrenchFranc
FrenchFranc 0.21 USDollar

3
USDollar
BritishPound
FrenchFranc
6
USDollar 0.5 BritishPound
USDollar 4.9 FrenchFranc
BritishPound 10.0 FrenchFranc
BritishPound 1.99 USDollar
FrenchFranc 0.09 BritishPound
FrenchFranc 0.19 USDollar

0
*/
