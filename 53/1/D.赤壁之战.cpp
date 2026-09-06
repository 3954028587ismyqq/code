#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;

const int64_t mod = 1e9 + 7;


int64_t t, n, m;
int64_t a[1010];
int64_t b[1010];
int64_t c[1010];
int64_t f[1010][1010];
void add(int64_t x, int64_t v) {
	while (x <= n) {
		c[x] = (c[x] + v) % mod;
		x += x & (-x);
	}
}
int64_t ask(int64_t x) {
	int64_t res = 0;
	while (x) {
		res += c[x];
		x -= x & (-x);
	}
	return res;
}
int main() {
	cin >> t;
	for (int64_t i = 1; i <= t; i++) {
		cin >> n >> m;
		for (int64_t i = 1; i <= n; i++) {
			cin >> a[i];
			b[i] = a[i];
		}
		sort(b + 1, b + n + 1);
		for (int64_t i = 1; i <= n; i++) {
			a[i] = lower_bound(b + 1, b + n + 1, a[i]) - b;
			a[i]++;
		}
		a[0] = 1;
		f[0][0] = 1;
		for (int64_t i = 1; i <= m; i++) {
			memset(c, 0, sizeof(c));
			add(a[0], f[i - 1][0]);
			for (int64_t j = 1; j <= n; j++) {
				f[i][j] = ask(a[j] - 1);
				add(a[j], f[i - 1][j]);
			}
		}
		int64_t ans = 0;
		for (int64_t i = 1; i <= n; i++) {
			ans = (ans + f[m][i]) % mod;
		}
		printf("Case #%lld: %lld\n", i, ans);
	}
	return 0;
}
