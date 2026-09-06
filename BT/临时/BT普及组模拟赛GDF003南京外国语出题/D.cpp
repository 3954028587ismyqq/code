#include <iostream>
#include <algorithm>
using namespace std;


int n, k;
int a[105][105];
bool vis[105][105];
int sum, ans, t = 0;
bool in(int x, int y) {
	return (x > 0 && x < n && y > 0 && y < n);
}
void dfs(int x, int y) {
	sum += a[x][y];
	vis[x][y] = 1;
	ans = max(ans, sum);
	for (int i = x - k; i <= x + k; i++) if (in(i, y) && a[i][y] > a[x][y] && !vis[i][y]) dfs(i, y);
	for (int i = y - k; i <= y + k; i++) if (in(x, i) && a[x][i] > a[x][y] && !vis[x][i]) dfs(x, i);
	vis[x][y] = 0;
	sum -= a[x][y];
}
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> a[i][j];
		}
	}
	sum = ans = 0;
	dfs(1, 1);
	cout << ans << endl;
	return 0;
}
