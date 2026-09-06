#include <iostream>
using namespace std;
const int64_t maxn = 1e6+10;
int64_t a[maxn];
int64_t n;
int64_t C[2][maxn];
int64_t lowbit(int64_t x) {
	return x & (-x);
}
inline void update(const int64_t& x, const int64_t& v, const int64_t& fg) {
	for (int64_t i = x; i <= n; i += lowbit(i)) {
		C[fg][i] += v;
	}
}
inline int64_t getsum(const int64_t& x, const int64_t& fg) {
	int64_t res = 0;
	for (int64_t i = x; i > 0; i -= lowbit(i)) {
		res += C[fg][i];
	}
	return res;
}
inline int64_t getans(const int64_t& x) {
	return (x + 1) * getsum(x, 0) - getsum(x, 1);
}

int64_t q;
int main() {
	scanf("%lld %lld", &n, &q);
	for (int64_t i = 1; i <= n; ++i) {
		cin >> a[i];
		update(i, a[i] - a[i - 1], 0);
		update(i, i * (a[i] - a[i - 1]), 1);
	}
	while (q--) {
		int64_t d, l, r, v;
		scanf("%lld", &d);
		if (d == 2) {
			scanf("%lld %lld", &l, &r);
			printf("%lld\n", getans(r) - getans(l - 1));
		} else {
			cin >> l >> r >> v;
			update(l, v, 0);
			update(r + 1, -v, 0);
			update(l, v * l, 1);
			update(r + 1, -v * (r + 1), 1);
			
		}
	}
	return 0;
}
