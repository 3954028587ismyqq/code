#include <iostream>
using namespace std;


string ss;
int s[15];
int n, k, ans = 0x3f3f3f;
void dfs(int dep, int x, int sum, int cnt) {
	if (dep == n) {
		if (cnt == 0) {
			ans = min(sum + x ,ans);
		}
		return;
	}
	if (n - dep - 1 < cnt) return;
	dfs(dep + 1, x * 10 + s[dep], sum, cnt);
	if (cnt > 0) {
		dfs(dep + 1, 0, sum + x * 10 + s[dep], cnt - 1);
	}
}
int main() {
	cin >> ss >> k;
	n = ss.size();
	for (int i = 0; i < n; i++) {
		s[i] = ss[i] - '0';
	}
	dfs(0, 0, 0, k - 1);
	cout << ans << endl;
	return 0;
}
