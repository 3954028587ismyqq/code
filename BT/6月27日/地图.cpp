#include <iostream>
#include <vector>
#include <queue>
using namespace std;


const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
vector<int> l;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;
	
	vector<string> grid(n);
	vector<vector<int>> f(n, vector<int>(n, -1));
	for (auto& row : grid) cin >> row;


	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (f[i][j] == -1) {
				queue<pair<int, int>> q;
				q.emplace(i, j);
				f[i][j] = l.size();
				int cnt = 1;

				while (!q.empty()) {
					auto [x, y] = q.front();
					q.pop();

					for (auto [dx, dy] : dirs) {
						int nx = x + dx, ny = y + dy;
						if (nx >= 0 && nx < n && ny >= 0 && ny < n &&
						    f[nx][ny] == -1 && grid[nx][ny] != grid[x][y]) {
							f[nx][ny] = f[x][y];
							cnt++;
							q.emplace(nx, ny);
						}
					}
				}
				l.push_back(cnt);
			}
		}
	}

	while (m--) {
		int x, y;
		cin >> x >> y;
		cout << l[f[x - 1][y - 1]] << '\n';
	}
	return 0;
}

