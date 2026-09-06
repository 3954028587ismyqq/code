#include <iostream>
using namespace std;


long long q;
long long n, m, ans, last, now;
long long num[100010], a[100010];
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
//	scanf("%lld%lld", &n, &m);
	cin >> n >> m;
	for (long long i = 0; i < n; i++) {
//		scanf("%lld", a + i);
		cin >> a[i];
	}
	last = now = n - 1;
	for (long long i = 0; i < n; i++) {
		num[i] = a[i] ^ a[(i + 1) % n];
		if (i != n - 1) ans += num[i];
	}
//	printf("%lld ", ans);
	cout << ans << " ";
	while (m--) {
		cin >> q;
		now = ((now - q) % n + n) % n;
		ans = ans + num[last] - num[now];
		last = now;
//		printf("%lld ", ans);
		cout << ans << " ";
	}
	return 0;
}
