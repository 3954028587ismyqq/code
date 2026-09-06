#include <iostream>
#include <cstring>
#include <queue>
using namespace std;
const int INF = 0x44444444;


int t, cnt;
int ex, ey;
int n, m, k;
int gater[10];
int gatec[10];
char maze[250][250];
int dp[250][250][1 << 5];
int dir [][2]{
	{0, 0},
	{1, 0},
	{-1, 0},
	{0, 1},
	{0, -1}
};
queue<int> que;
int main() {
	cin >> t;
	while (t--) {
		cnt = 0;
		memset(dp, 0x44, sizeof(dp));
		cin >> n >> m >> k;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++) {
				cin >> maze[i][j];
				switch(maze[i][j]) {
				case '$':
					cnt++;
					gater[cnt] = i;
					gatec[cnt] = j;
				case 'S':
					que.push(i);
					que.push(j);
					que.push(0);
					dp[i][j][0] = 0;
				case 'E':
					ex = i;
					ey = j;
				}
			}
		}
		while(que.size()) {
			int tr, tc, ts;
			tr = que.front(), que.pop();
			tc = que.front(), que.pop();
			ts = que.front(), que.pop();
			for (int i = 1; i <= 4; i++) {
				int r, c, t, s;
				r = tr + dir[i][0];
				c = tc + dir[i][1];
				if (r < 1 || r > n || c < 1 || c > m || maze[r][c] == '#') {
					continue;
				}
				t = dp[tr][tc][ts] + 1;
				s = ts;
				if ('0' <= maze[r][c] && maze[r][c] <= '4') {
					s |= (1 << (maze[r][c] - '0'));
				}
				if (dp[r][c][s] < t) {
					continue;
				}
				if (maze[r][c] == '$') {
					for (int j = 1; j <= cnt; j++) {
						if (t < dp[gater[j]][gatec[j]][s]) {
							dp[gater[j]][gatec[j]][s] = t;
							que.push(gater[j]);
							que.push(gatec[j]);
							que.push(s);
						}
					}
				} else {
					dp[r][c][s] = t;
					if (maze[r][c] == 'E' && s == (1 << k) - 1) {
						continue;
					}
					que.push(r);
					que.push(c);
					que.push(s);
				}
			}
		}
		int s = (1 << k) - 1;
		if (dp[ex][ey][s] == INF) {
			cout << "oop!" << endl;
		} else {
			cout << dp[ex][ey][s] << endl;
		}
	}
	return 0;
}
