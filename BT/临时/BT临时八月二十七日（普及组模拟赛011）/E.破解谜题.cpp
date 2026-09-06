#include <unordered_map>
#include <iostream>
#include <queue>
using namespace std;


int r, c, n, x;
unordered_map<int, int> depth;
unordered_map<int, unordered_map<int, char>> a;
unordered_map<int, unordered_map<int, int>> path;
void bfs(int start_x, int start_y, int from) {
	queue<pair<int, int>> q;
	q.push({start_x, start_y});
	
	while (!q.empty()) {
		auto [x, y] = q.front();
		q.pop();
		
		path[from][x] = y;
		depth[from] = x;
		
		if (a[x + 1][y] != 'O' && a[x + 1][y] != '.') return;
		if (a[x + 1][y] == '.') {
			q.push({x + 1, y});
			continue;
		}
		if (y > 1 && a[x + 1][y - 1] == '.' && a[x][y - 1] == '.') {
			q.push({x + 1, y - 1});
			continue;
		}
		if (y < c && a[x + 1][y + 1] == '.' && a[x][y + 1] == '.') {
			q.push({x + 1, y + 1});
			continue;
		}
		break;
	}
}

int main() {
	cin >> r >> c >> n;
	for (int i = 1; i <= r; i++) {
		for (int j = 1; j <= c; j++) {
			cin >> a[i][j];
		}
	}
	
	for (int i = 1; i <= c; i++) bfs(1, i, i);
	
	for (int i = 1; i <= n; i++) {
		cin >> x;
		while (depth[x] > 0 && a[depth[x]][path[x][depth[x]]] != '.') {
			depth[x]--;
		}
		bfs(depth[x], path[x][depth[x]], x);
		a[depth[x]][path[x][depth[x]]] = 'O';
	}
	
	for (int i = 1; i <= r; i++) {
		for (int j = 1; j <= c; j++) {
			cout << a[i][j];
		}
		cout << endl;
	}
	
	return 0;
}

