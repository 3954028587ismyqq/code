#include <iostream>
#include <cstring>
#include <queue>
#include <tuple>
using namespace std;


int tx, ty;
int c, t, n, m, q;
int x1, y1, x2, y2;
int ans[3010][3010];
bool can[100010][10];
char maze[3010][3010];
queue<tuple<int, int, int>> a;
int dx[]{0x0, -1, -1, -1, 0, 0, 1, 1, 1};
int dy[]{0x0, -1, 0, 1, -1, 1, -1, 0, 1};
inline bool in_maze(int x, int y) {
	return (1 <= x && x <= n && 1 <= y && y <= n);
}
int main() {
	cin >> c >> t;
	while (t--) {
		memset(ans, -1, sizeof(ans));
		cin >> n >> m >> q >> x1 >> y1;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				cin >> maze[i][j];
			}
		}
		char c;
		for (int i = 1; i <= m; i++) {
			for (int j = 1; j <= 8; j++) {
				cin >> c;
				can[i][j] = (c == '1');
			}
		}
		a.push({x1, y1, 0});
		while (a.size()) {
			auto[x, y, step] = a.front();
			a.pop();
			if (ans[x][y] == -1) {
				ans[x][y] = step;
			}
			if (step == m) continue;
			for (int i = 1; i <= 8; i++) {
				tx = x + dx[i];
				ty = y + dy[i];
				if (can[step + 1][i] && in_maze(tx, ty)) {
					a.push({tx, ty, step + 1});
				}
			}
			a.push({x, y, step + 1});
		}
//		for (int i = 1; i <= n; i++) {
//			for (int j = 1;j <= n; j++) {
//				cout << ans[i][j] << " ";
//			}
//			cout << endl;
//		}
//		cout << endl;
		while (q--) {
			cin >> x2 >> y2;
			cout << ans[x2][y2] << endl;
		}
	}
	return 0;
}
