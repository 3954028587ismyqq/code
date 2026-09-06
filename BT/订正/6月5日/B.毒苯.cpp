#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int cnt;
int n, m, t;
int a[510][510];
bool vis[510][510];
int dx[]{1, -1, 0, 0};
int dy[]{0, 0, 1, -1};
vector<pair<int, int>> ask;

struct cmp {
	bool operator()(pair<int, int> t1, pair<int, int> t2) {
		auto[x, y] = t1;
		auto[i, j] = t2;
		return a[x][y] > a[i][j];
	}
};
int x;
priority_queue<pair<int, int>, vector<pair<int, int>>, cmp> q;
int main() {
	scanf("%d%d%d", &n, &m , &t);
	for (int i = 0; i <= n + 1; i++) {
		for (int j = 0; j <= m + 1; j++) {
			if (i % (n + 1) && j % (m + 1)) {
				scanf("%d", &a[i][j]);
				if (i == 1) {
					q.push({1, j});
				}
			} else vis[i][j] = true;
		}
	}
	for (int i = 1; i <= t; i++) {
		scanf("%d", &x);
		ask.emplace_back(i, x);
	}
	sort(ask.begin(), ask.end(), [](const auto& x, const auto& y){return x.second < y.second;});
//	cout << string(m, '-');
	for (auto&[id, v] : ask) {
		while (!q.empty()) {
			auto[x, y] = q.top();
			if (a[x][y] > v) break;
			q.pop();
			if (vis[x][y]) continue;
			vis[x][y] = true;
			cnt++;
			for (int i = 0; i < 4; i++) {
				int tx, ty;
				tx = x + dx[i];
				ty = y + dy[i];
				if (!vis[tx][ty]) {
					q.push({tx, ty});
				}
			}
		}
//		{
//			cout << "|\n";
//			for (int i = 0; i <= n; i++) {
//				if (!i) {
//					cout << "\033[33m" << v << "\033[0m" + string(m - 1, ' ') + "|\n";
//					continue;
//				}
//				for (int j = 1; j <= m; j++) {
//					cout << (vis[i][j] ? "\033[32m" : "\033[31m") << a[i][j] << "\033[0m";
//				}
//				cout << "|\n";
//			}
//			cout << string(m, ' ');
//		}
//		cout << string(m, '\r') + string(m, '-');
		v = cnt;
	}
//	cout << "|\n";
	sort(ask.begin(), ask.end());
	for (const auto&[id, v] : ask) {
		printf("%d\n", v);
	}
	return 0;
}
