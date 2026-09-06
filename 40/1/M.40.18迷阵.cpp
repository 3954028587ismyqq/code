#include <unordered_set>
#include <algorithm>
#include <iostream>
#include <cstring>
#include <vector>
#include <cmath>
#include <set>
using namespace std;
using pos = pair<int, int>;


struct node {
	int id, w;
};
int n, m;
vector<pos> point;
double dis[210][2];
unordered_set<int> vis[210][2];
double get_dis(const int& a, const int& b) {
	int x_dis = abs(point[a].first - point[b].first);
	int y_dis = abs(point[a].second - point[b].second);
	return sqrt(x_dis * x_dis + y_dis * y_dis);
}
struct statu {
	int id;
	bool flag; // 0最短, 1次短
	double getG() const {
		// A* 估价函数
//		return 0;
		return get_dis(id, n);
	}
	bool operator<(const statu& o) const {
		// A* 优先队列比较函数
		return dis[id][flag] + getG() < dis[o.id][o.flag] + o.getG();
	}
};
vector<int> g[210];
set<statu> task_queue;
// 更新平衡树
void update(int id, bool flag) {
	auto t = task_queue.find({id, flag});
	if (t != task_queue.end()) {
		task_queue.erase(t);
	}
	task_queue.insert({id, flag});
}
int main() {
	freopen("test.in", "r", stdin);
	for (int i = 0; i <= 200; i++) {
		dis[i][0] = dis[i][1] = 0x3f3f3f3f;
	}
	cin >> n >> m;
	point.resize(n + 1);
	for (int i = 1; i <= n; i++) {
		auto&[x, y] = point[i];
		cin >> x >> y;
	}
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dis[1][0] = 0;
	task_queue.insert({1, 0});
	while (task_queue.size()) {
		auto[u, flag] = *(task_queue.begin());
		task_queue.erase(task_queue.begin());
		printf("\033[35mGet heap top:{\033[36m%d, %s\033[35m}\n\033[0m", u, (flag ? "\033[33mnext short" : "\033[32mshortest"));
		for (const int& v : g[u]) {
			printf("\tGet egde:\033[36m%d(%d, %d)\033[0m==%.2f==>\033[36m%d(%d, %d)\033[0m     ", u, point[u].first, point[u].second, get_dis(u, v), v, point[v].first, point[v].second);
			if (vis[u][flag].find(v) == vis[u][flag].end()) {
				printf("\033[32mNot visit\n\033[0m");
				vis[u][flag].insert(v);
				if (dis[u][flag] + get_dis(v, u) < dis[v][0]) {
					// 找到更短路径
					dis[v][1] = dis[v][0];
					dis[v][0] = dis[u][flag] + get_dis(v, u);
					update(v, 0);
					update(v, 1);
                  printf("\t\t\033[32mupdate shortest path:   %.2f + %.2f = %.2f\n\033[0m", dis[u][flag], get_dis(v, u), dis[v][0]);
				} else if (dis[u][flag] + get_dis(v, u) < dis[v][1]) {
					// 找到更短的次短路径
					dis[v][1] = dis[u][flag] + get_dis(v, u);
					update(v, 1);
                  printf("\t\t\033[33mupdate next short path: %.2f + %.2f = %.2f\n\033[0m", dis[u][flag], get_dis(v, u), dis[v][1]);
				} else {
                  printf("\t\t\033[31mNo update!!!\n\033[0m");
				}
			} else {
				printf("\033[31mIs visited, so pass update\n\033[0m");
			}
		}
	}
	for (int i = 1; i <= n; i++) {
	  cout << dis[i][0] << "\t" << dis[i][1] << endl;
	}
	if (dis[n][1] >= 1e90) printf("-1");
	else printf("%.2f", dis[n][1]);
	return 0;
}

