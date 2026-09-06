#include <algorithm>
#include <iostream>
using namespace std;


int a[200010];
int b[200010];
long long ans;
long long n, m;
long long pa, pb, va, vb;
int main() {
	scanf("%lld %lld", &n, &m);
	for (int i = 1; i <= n - 1; i++) scanf("%d", &a[i]);
	for (int i = 1; i <= m - 1; i++) scanf("%d", &b[i]);
	sort(a + 1, a + n, [](int a, int b){return a > b;});
	sort(b + 1, b + m, [](int a, int b){return a > b;});
	pa = pb = 1;
	while (pa < n || pb < m) {
		va = (uint64_t)a[pa] * pb;
		vb = (uint64_t)b[pb] * pa;
		if (a[pa] >= b[pb]) {
			ans += va;
			pa++;
		} else {
			ans += vb;
			pb++;
		}
	}
	printf("%lld\n", ans);
	return 0;
}
