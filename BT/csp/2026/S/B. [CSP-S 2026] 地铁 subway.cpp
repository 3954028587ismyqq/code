#include <iostream>
#include <cstring>
#include <vector>
using namespace std;

// 1. INF 和 f 数组必须用 long long，防止相加溢出
const long long INF = 0x3f3f3f3f3f3f3f3f; 

int w[500010]; // 站点出/进站时间
int c, n, m, d, k, a, t, q;
long long f[505][505]; // 线路之间的最短换乘时间 (long long)
vector<pair<int, int>> lines_at_station[500010];

int main() {
	// 2. 必加：关闭流同步，提速 I/O
	ios::sync_with_stdio(false);
	cin.tie(0);
	
	cin >> c >> n >> m >> d >> q;
	for (int i = 1; i <= m; ++i) {
		cin >> w[i]; 
	}
	for (int i = 1; i <= n; ++i) {
		cin >> k;
		for (int j = 1; j <= k; ++j) {
			cin >> a >> t;
			lines_at_station[a].push_back({i, t});
		}
	}
	
	// 3. 初始化 Floyd 矩阵
	memset(f, 0x3f, sizeof(f));
	for (int i = 1; i <= n; ++i) {
		f[i][i] = 0;
	}
	
	// 4. 遍历所有站，建立线路之间的换乘边
	for (int s = 1; s <= m; ++s) {
		int sz = lines_at_station[s].size();
		for (int i = 0; i < sz; ++i) {
			for (int j = 0; j < sz; ++j) {
				if (i == j) continue; // 优化：跳过自环
				int line_u = lines_at_station[s][i].first;
				int time_u = lines_at_station[s][i].second;
				int line_v = lines_at_station[s][j].first;
				int time_v = lines_at_station[s][j].second;
				f[line_u][line_v] = min(f[line_u][line_v], (long long)time_u + time_v);
			}
		}
	}
	
	// 5. 跑 Floyd 求任意两线路之间的最小换乘代价（极速版）
	for (int k = 1; k <= n; ++k) {
		for (int i = 1; i <= n; ++i) {
			// 提取 f[i][k]，减少内存访问
			long long fik = f[i][k];
			if (fik == INF) continue; // 优化：如果不可达则跳过内层循环
			for (int j = 1; j <= n; ++j) {
				// 用 if 替代 min，减少函数调用开销
				if (f[i][j] > fik + f[k][j]) {
					f[i][j] = fik + f[k][j];
				}
			}
		}
	}
	
	// 6. 处理查询
	while (q--) {
		int x, y;
		cin >> x >> y;
		long long ans = INF;
		for (auto u : lines_at_station[x]) {
			for (auto v : lines_at_station[y]) {
				int line_u = u.first, time_u = u.second;
				int line_v = v.first, time_v = v.second;
				long long cost = (long long)w[x] + time_u + f[line_u][line_v] + time_v + w[y];
				if (cost < ans) ans = cost;
			}
		}
		cout << ans << '\n';
	}
	return 0;
}
