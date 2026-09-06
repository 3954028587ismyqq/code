#include <iostream>
using namespace std;


long long n, x;
long long ret, pos;
long long a[1000010];
long long ans[1000010];
int main() {
	scanf("%lld %lld", &n, &x);
	for (long long i = 1; i <= n; ++i) {
		scanf("%lld", a + i);
	}
	a[n + 1] = a[n] + x;
	ret = a[n] + x;
	pos = n;
	for (long long i = x; i >= 1; --i) {
		while (a[pos] + i <= a[pos + 1] && pos >= 1) --pos;
		if (pos != 0)
			ret = min(ret, max(a[n] + i, a[pos] + x));
		else
			ret = min(ret, a[n] + i);
		ans[i] = ret;
	}
	for (long long i = 1; i <= x; ++i) {
		printf("%lld\n", ans[i]);
	}
	return 0;
}

