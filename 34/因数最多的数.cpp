#include <iostream>
using namespace std;


long long t, n, ans, mc;
const long long prime[]{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
void dfs(long long u, long long m, long long x, long long cnt) {
	if (cnt > mc) {
		mc = cnt;
		ans = x;
	} else if (cnt == mc && x < ans) {
		ans = x;
	}
	if (u == 15) return ;
	for (long long i = 1; i <= m; i++) {
		x *= prime[u];
		if (x > n) break;
		dfs(u + 1, i, x, cnt * (i + 1));
	}
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		mc = 0;
		dfs(0, 60, 1, 1);
		cout << ans << endl;
	}
	return 0;
}
