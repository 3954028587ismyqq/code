#include <iostream>
using namespace std;
const int N = 15;
int n, k;
int a[N], ans[N] = {1};
int gcd(int a, int b) {
	if (b == 0) {
		return a;
	} else {
		return gcd(b, a % b);
	}
}
void dfs(int dep, int len) {
	if (dep == n) {
		if (len == k) {
			for (int i = 1; i <= len; i++) {
				cout << ans[i] << " ";
			}
			cout << endl;
		}
		return;
	}
	if (gcd(ans[len], a[dep + 1]) == 1) {
		ans[len + 1] = a[dep + 1];
		dfs(dep + 1, len + 1);
	}
	dfs(dep + 1, len);
}
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	dfs(0, 0);
	return 0;
}
