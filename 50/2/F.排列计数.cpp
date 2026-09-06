#include <iostream>
using namespace std;

const int64_t mod = 1e9 + 7;


int64_t n, ans;
int64_t a[200010];
int64_t c[200010];
int64_t fact[200010];
void fact_init() {
	fact[0] = 1;
	for (int64_t i = 1; i <= n; i++) {
		fact[i] = (fact[i - 1] * i) % mod;
	}
}
int lowbit(int x) {
	return x&(-x);
}
void update(int x, int v) {
	while (x <= n) {
		c[x] += v;
		x += lowbit(x);
	}
}
int query(int x) {
	int ret = 0;
	while (x) {
		ret += c[x];
		x -= lowbit(x);
	}
	return ret;
}
int main() {
	cin >> n;
	fact_init();
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		update(a[i], 1);
	}
	for (int64_t i = 1; i <= n; i++) {
		ans = (ans + (query(a[i] - 1)) * fact[n - i]) % mod;
		update(a[i], -1);
	}
	cout << ans + 1 << endl;
	return 0;
}
