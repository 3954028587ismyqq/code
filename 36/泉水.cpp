#include <iostream>
using namespace std;


int n, ans = 0x3fffffff;
int ti[20][20];
bool vis[20];
void dfs(int x, int y) {
	if (x == n) {
		ans = min(ans, y);
		return;
	}
	if (vis[x]) {
		dfs(x + 1, y);
		return;
	}
	vis[x] = 1;
	for (int i = x + 1; i <= n; i++) {
		if (vis[i] == 0 && y + ti[x][i] < ans) {
			vis[i] = 1;
			dfs(x + 1, y + ti[x][i]);
			vis[i] = 0;
		}
	}
	vis[x] = 0;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> ti[i][j];
		}
	}
	dfs(1, 0);
	cout << ans << endl;
	return 0;
}
