#include <iostream>
#include <cstring>
#include <deque>
using namespace std;


int a[1010][1010];
deque<int> qx, qy;
int dx[] {0, 0, -1, 1};
int dy[] {-1, 1, 0, 0};
int n, m, k, q, vis[45];
int dis[45][1010][1010]; // dis[c][i][j]：从 (i, j) 到达c联通块的最少步数
deque<int> cx[45], cy[45];
int main() {
	cin >> n >> m >> k;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
			cx[a[i][j]].push_back(i);
			cy[a[i][j]].push_back(j);
		}
	}
	for (int c = 1; c <= k; c++) {
		qx.clear();
		qy.clear();
		memset(vis, 0, sizeof(vis));
		vis[c] = 1;
		for (size_t i = 0; i < cx[c].size(); i++) {
			int ux, uy;
			ux = cx[c][i];
			uy = cy[c][i];
			dis[c][ux][uy] = 1;
			qx.push_back(ux);
			qy.push_back(uy);
		}
		while (qx.size()) {
			int ux, uy, dist;
			ux = qx.front();
			qx.pop_front();
			uy = qy.front();
			qy.pop_front();
			dist = dis[c][ux][uy];
			for (int i = 0; i < 4; i++) {
				int tx = ux + dx[i], ty = uy + dy[i];
				if (tx < 1 || tx > n || ty < 1 || ty > m) continue;
				if (!dis[c][tx][ty]) {
					dis[c][tx][ty] = dist + 1;
					qx.push_back(tx);
					qy.push_back(ty);
				}
			}
			int col = a[ux][uy];
			if (!vis[col]) {
				vis[col] = 1;
				for (int i = 0; i < cx[col].size(); i++) {
					int tx, ty;
					tx = cx[col][i];
					ty = cy[col][i];
					if (!dis[c][tx][ty]) {
						dis[c][tx][ty] = dist + 1;
						qx.push_back(tx);
						qy.push_back(ty);
					}
				}
			}
		}
	}
	cin >> q;
	while (q--) {
		int x1, x2, y1, y2, ans;
		cin >> x1 >> y1 >> x2 >> y2;
		ans = abs(x1 - x2) + abs(y1 - y2);
		for (int i = 1; i <= n; i++) {
			if (!dis[i][x1][y1] || !dis[i][x2][y2]) continue;
			ans = min(ans, dis[i][x1][y1] + dis[i][x2][y2] - 1);
		}
		cout << ans << endl;
	}
	return 0;
}
