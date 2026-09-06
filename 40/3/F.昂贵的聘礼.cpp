#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;

const int N = 110, INF = 0x3f3f3f3f;
int n, m;
int w[N][N], level[N]; // w是邻接矩阵存图，level是每个点的等级
int dist[N]; // dij的数组
bool st[N]; // dij的数组

// 朴素版的dijkstra，down和up是等级区间的范围
int dijkstra(int down, int up) {
	memset(dist, 0x3f, sizeof dist);
	memset(st, 0, sizeof st);
	dist[0] = 0;
	for (int i = 1; i <= n + 1; i++) {
		int t = -1;
		for (int j = 0; j <= n; j++) {
			if (!st[j] && (t == -1 || dist[t] > dist[j])) {
				t = j;
			}
		}
		st[t] = true;
		for (int j = 1; j <= n; j++) {
			// j点的等级必须在之间，down<=level[j]<=up
			// 只能是区间范围，才去更新当前的dist[j]
			if (level[j] >= down && level[j] <= up) {
				dist[j] = min(dist[j], dist[t] + w[t][j]);
			}
		}
	}
	return dist[1];
}

int main() {
	cin >> m >> n;
	memset(w, 0x3f, sizeof w); // 初始化邻接矩阵成最大值
	for (int i = 1; i <= n; i++) w[i][i] = 0; // 初始化自己到自己是0
	
	for (int i = 1; i <= n; i++) {
		int price, cnt; // price价格，cnt多少个替换
		cin >> price >> level[i] >> cnt;
		// 虚拟点是0号点
		// 虚拟点0号点连向i的一条边，然后设价格是price
		// 题目没有说重边，我们做一个min去掉重边
		w[0][i] = min(price, w[0][i]);
		// 读入cnt个替代品。
		while (cnt--) {
			int id, cost; // 编号和需要消耗的价格，价格就是边权
			cin >> id >> cost;
			// 从id连向i的一条边，做一个min去重边
			w[id][i] = min(w[id][i], cost);
		}
	}
	
	int res = INF;
	// 枚举所有可能的等级的最小值，等级区间必然跟1号点相关
	// 因为根据提议，如果超过1号点的等级范围，则兑换不了
	// 1号点的等级最小的值i, 就是Level[1]-m
	for (int i = level[1] - m; i <= level[1]; i++) {
		res = min(res, dijkstra(i, i + m)); // 做每一个区间的dij然后取最小res值
	}
	
	cout << res << endl;
	
	return 0;
}

