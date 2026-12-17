#include <algorithm>
#include <iostream>
using namespace std;


int n, m;
int ans = 0;
int a[25][25], b[25];
void dfs(int cnt, int num) {
	if (cnt > n) {
		for (int i = 1; i <= m; i++) {
			if (b[i] < 0) return;
		}
		ans = max(ans, num);
		return ;
	}
	dfs(cnt + 1, num);
	for (int i = 1; i <= m; i++) {
		b[i] += a[cnt][i];
	}
	dfs(cnt + 1, num + 1);
	for (int i = 1; i <= m; i++) {
		b[i] -= a[cnt][i];
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
		}
	}
	dfs(1, 0);
	cout << ans << endl;
	return 0;
}
