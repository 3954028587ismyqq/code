#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;  
const int dx[] = {-1, 1, 0, 0};
const int dy[] = {0, 0, -1, 1};
int n, m, k;
int sx, sy, ex, ey;
vector<string> grid;  
vector<vector<int>> d1, d2;
bool check(int x, int y) {
	return x >= 0 && x < n && y >= 0 && y < m && grid[x][y] == '.';
}
int bfs() {
	if (sx == ex && sy == ey) return 0;
	queue<pii> q1, q2;
	d1.assign(n, vector<int>(m, -1));  
	d2.assign(n, vector<int>(m, -1));  
	q1.emplace(sx, sy);  
	d1[sx][sy] = 0;      
	q2.emplace(ex, ey);  
	d2[ex][ey] = 0;     
	while (!q1.empty() && !q2.empty()) {
		if (q1.size() > q2.size()) {
			swap(q1, q2);  
			swap(d1, d2);  
		}
		int sz = q1.size();  
		while (sz--) {       
			auto [x, y] = q1.front();  
			q1.pop();
			for (int dir = 0; dir < 4; dir++) {
				for (int step = 1; step <= k; step++) {
					int nx = x + dx[dir] * step;
					int ny = y + dy[dir] * step;
					if (!check(nx, ny)) break;
					if (d2[nx][ny] != -1) {
						return d1[x][y] + 1 + d2[nx][ny];
					}
					if (d1[nx][ny] == -1) {
						d1[nx][ny] = d1[x][y] + 1;  
						q1.emplace(nx, ny);         
					} else if (d1[nx][ny] == d1[x][y] + 1) {
						continue;  
					} else {
						break;
					}
				}
			}
		}
	}
	return -1;
}

int main() {
	ios::sync_with_stdio(false);  
	cin.tie(0);
	cin >> n >> m >> k;                     
	cin >> sx >> sy >> ex >> ey;            
	sx--; sy--; ex--; ey--;                 
	grid.resize(n);                         
	for (int i = 0; i < n; i++) {
		cin >> grid[i];
	}
	cout << bfs() << endl;
	return 0;
}

