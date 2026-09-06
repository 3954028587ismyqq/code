#include<iostream>
using namespace std;
using ll = long long;


ll n, m, k, ans;
ll cal(ll x) {
	return x * (x - 1) / 2;
}
int main() {
	scanf("%lld %lld %lld", &n, &m, &k);
	for (ll i = 2; i <= m; i++) {
		ll len = k / i;
		ll r = k % i;
		if (len >= n) continue;
		ans = max(cal(len) * cal(i) + cal(r) * len, ans);
	}
	for (ll i = 2; i <= n; i++) {
		ll len = k / i;
		ll r = k % i;
		if (len >= m) continue;
		ans = max(cal(len) * cal(i) + cal(r) * len, ans);
	}
	printf("%lld", ans);
	return 0;
}
