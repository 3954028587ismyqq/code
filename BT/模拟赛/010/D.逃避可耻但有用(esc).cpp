#include <iostream>
#include <tuple>
#include <queue>
using namespace std;


int n;
int a[1010][1010];
bool vis[1010][1010][2];
int dx[]{0x0, -1, 1, 0, 0};
int dy[]{0x0, 0, 0, -1, 1};
queue<tuple<int, int, int, bool>> q;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> a[i][j];
		}
	}
	q.push({1, 1, 1, 0});
	q.push({1, 1, 1, 1});
	vis[1][1][0] = vis[1][1][1] = 1;
	while (q.size()) {
		auto[x, y, step, dir] = q.front();
		q.pop();
		if (x == n && y == n) {
			cout << step << endl;
			return 0;
		}
		for (int i = 1; i <= 4; i++) {
			int tx, ty;
			tx = x + dx[i];
			ty = y + dy[i];
			if (1 <= tx && tx <= n && 1 <= ty && ty <= n && !vis[tx][ty][!dir]) {
				if (dir == 0 && a[x][y] < a[tx][ty]) {
					q.push({tx, ty, step + 1, !dir});
					vis[tx][ty][!dir] = 1;
				}
				if (dir == 1 && a[x][y] > a[tx][ty]) {
					q.push({tx, ty, step + 1, !dir});
					vis[tx][ty][!dir] = 1;
				}
			}
		}
	}
	cout << -1 << endl;
	return 0;
}
