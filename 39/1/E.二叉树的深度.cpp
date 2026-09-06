#include <iostream>
#include <deque>
using namespace std;


int n, ans = 0;
int l[1000010];
int r[1000010];
void dfs(int dep, int u) {
	if (l[u] == 0 && r[u] == 0) {
		ans = max(ans, dep);
		return;
	}
	dfs(dep + 1, l[u]);
	dfs(dep + 1, r[u]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> l[i] >> r[i];
	dfs(1, 1);
	cout << ans << endl;
	return 0;
}
