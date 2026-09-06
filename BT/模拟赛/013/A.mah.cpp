#include <iostream>
#include <cstring>
#include <queue>
using namespace std;


int w, h;
int maze[80][80];
int dist[80][80];
int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};
inline bool in(int x, int y) {
	return x >= 0 && x <= w + 1 && y >= 0 && y <= h + 1;
}
int bfs(int sx, int sy, int tx, int ty) {
	if (sx == tx && sy == ty) return 0;
	for (int i = 0; i <= w + 1; i++) {
		for (int j = 0; j <= h + 1; j++) {
			dist[i][j] = -1;
		}
	}
	queue<pair<int, int> > q;
	dist[sx][sy] = 0;
	q.push(make_pair(sx, sy));
	while (!q.empty()) {
		pair<int, int> cur = q.front(); q.pop();
		int x = cur.first, y = cur.second;
		int curDist = dist[x][y];
		for (int d = 0; d < 4; d++) {
			int nx = x + dx[d], ny = y + dy[d];
			while (in(nx, ny)) {
				if (maze[nx][ny] == 1 && !(nx == tx && ny == ty))
					break;
				if (dist[nx][ny] == -1 || dist[nx][ny] > curDist + 1) {
					dist[nx][ny] = curDist + 1;
					if (nx == tx && ny == ty)
						return dist[nx][ny];
					q.push(make_pair(nx, ny));
				}
				nx += dx[d];
				ny += dy[d];
			}
		}
	}
	return 0;
}
int main() {
	cin >> w >> h;
	cin.ignore(); 
	memset(maze, 0, sizeof(maze));
	for (int y = 1; y <= h; y++) {
		string line;
		while (line.empty()) getline(cin, line);
		for (int x = 1; x <= w; x++) {
			if (x - 1 < (int)line.size() && line[x - 1] == 'X')
				maze[x][y] = 1;
		}
	}
	int x1, y1, x2, y2;
	while (cin >> x1 >> y1 >> x2 >> y2) {
		if (x1 == 0 && y1 == 0 && x2 == 0 && y2 == 0)
			break;
		int ans = bfs(x1, y1, x2, y2);
		cout << ans << endl;
	}
	return 0;
}
