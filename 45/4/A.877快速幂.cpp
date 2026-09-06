#include <iostream>
using namespace std;


uint64_t t, n, m, p, x, ans;
int main() {
	scanf("%lld", &t);
	while (t--) {
		scanf("%lld%lld%lld", &n, &m, &p);
		x = n, ans = 1;
		while (m) {
			if (m & 1) ans = ans * x % p;
			x = x * x % p;
			m >>= 1;
		}
		printf("%lld\n", ans);
	}
	return 0;
}
