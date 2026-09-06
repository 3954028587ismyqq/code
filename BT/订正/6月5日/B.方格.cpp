#include <iostream>
#include <cstring>
#include <queue>
#include <tuple>
using namespace std;

const uint64_t mod = 1e9 + 7;


char t;
uint64_t n, m;
bool vis[1010][1010];
bool maze[1010][1010];
int mx[]{1, -1, 0, 0};
int my[]{0, 0, 1, -1};
uint64_t cnt[1010][1010];
uint64_t minn[1010][1010];
queue<tuple<uint64_t, uint64_t, uint64_t>> q;
int main() {
	memset(minn, 0x3f, sizeof(minn));
	cin >> n >> m;
	for (uint64_t i = 1; i <= n; i++) {
		for (uint64_t j = 1; j <= m; j++) {
			cin >> t;
			maze[i][j] = (t == '.');
		}
	}
	cnt[1][1] = 1;
	q.push({1, 1, 0});
	while (q.size()) {
		auto[x, y, step] = q.front();
		vis[x][y] = true;
		q.pop();
		for (uint64_t i = 0; i < 4; i++) {
			uint64_t dx, dy;
			dx = x + mx[i];
			dy = y + my[i];
			if (1 <= dx && 1 <= dy && dx <= n && dy <= m && maze[dx][dy] && !vis[dx][dy]) {
				if (step + 1 < minn[dx][dy]) {
					minn[dx][dy] = min(minn[dx][dy], step + 1);
					cnt[dx][dy] = (cnt[dx][dy] + cnt[x][y]) % mod;
					q.push({dx, dy, step + 1});
				} else if (step + 1 == minn[dx][dy]) {
					minn[dx][dy] = min(minn[dx][dy], step + 1);
					cnt[dx][dy] = (cnt[dx][dy] + cnt[x][y]) % mod;
				}
			}
		}
	}
	cout << cnt[n][m] << endl;
	return 0;
}
