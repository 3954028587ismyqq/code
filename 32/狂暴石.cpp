#include <iostream>
using namespace std;


long long n, ans = 0x3fffffff;
long long a[50], b[50];
void dfs(long long dep, long long x, long long y, bool f) {
	if (f) ans = min(abs(x - y), ans);
	if (dep > n) return;
	dfs(dep + 1, x * a[dep], y + b[dep], true);
	dfs(dep + 1, x, y, f);
}
int main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i] >> b[i];
	}
	dfs(1, 1, 0, false);
	cout << ans << endl;
	return 0;
}
