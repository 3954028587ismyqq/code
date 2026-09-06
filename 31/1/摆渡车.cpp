#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;


int n, m, ans;
int t[600], f[600][600];
int dfs(int k, int g) {
	if (f[k][g] != -1) return f[k][g];
	if (k == 1) return f[k][g] = g;
	int ans = 0x3fffffff;
	for (int i = 0; i < 2 * m; i++) {
		if (t[k - 1] + i == t[k] + g) {
			ans = min(ans, dfs(k - 1, i) + g);
		}
		if (t[k - 1] + i + m <= t[k] + g) {
			ans = min(ans, dfs(k - 1, i) + g);
		}
	}
	return f[k][g] = ans;
}
int main() {
	cin >> n >> m;
	ans = 0x3fffffff;
	for (int i = 1; i <= n; i++) {
		cin >> t[i];
	}
	sort(t + 1, t + n + 1);
	memset(f, -1, sizeof(f));
	for (int i = 0; i < 2 * m; i++) {
		ans = min(ans, dfs(n, i));
	}
	cout << ans << endl;
	return 0;
}
