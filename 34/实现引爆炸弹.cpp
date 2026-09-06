#include <iostream>
using namespace std;


int n, m, cnt = 0;
bool a[1010][1010];
int row[1010], col[1010];
void dfs(int x, int y) {
	a[x][y] = 0;
	if (!row[x]) {
		row[x] = 1;
		for (int i = 1; i <= m; i++) {
			if (a[x][i] == 1) {
				dfs(x, i);
			}
		}
	}
	if (!col[y]) {
		col[y] = 1;
		for (int i = 1; i <= n; i++) {
			if (a[i][y] == 1) {
				dfs(i, y);
			}
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			char t;
			cin >> t;
			a[i][j] = t == '1';
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (a[i][j] == 1) {
				cnt++;
				dfs(i, j);
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
