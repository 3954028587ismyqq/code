#include <iostream>
#include <cstring>
using namespace std;


int c[55];
int n, v, m, ans;
void dfs(int i) {
	if (i > n) {
		ans = max(ans, v);
		return;
	}
	if (v + c[i] <= m) {
		v += c[i];
		dfs(i + 1);
		v -= c[i];
	}
	if (v - c[i] >= 0) {
		v -= c[i];
		dfs(i + 1);
		v += c[i];
	}
}
int main() {
	cin >> n >> v >> m;
	for (int i = 1; i <= n; i++) {
		cin >> c[i];
	}
	dfs(1);
	cout << ans << endl;
	return 0;
}
