#include <iostream>
using namespace std;
using ll = long long;
const ll p = 5000011;


ll C(ll a, ll b);
ll n, a, b, k, res;
ll qpow(ll a, ll b);
ll lucas(ll a, ll b);
int main() {
	cin >> n >> k;
	res = 0;
	for (int m = 0; m <= n; m++) {
		ll t = n - (m - 1) * k;
		if (t < m) break;
		res = (res + lucas(t, m)) % p;
//		printf("t:%lld m:%d lucas:%lld\n", t, m, lucas(t, m));
	}
	cout << res << endl;
	return 0;
}
ll qpow(ll a, ll b) {
	static ll ans, x;
	ans = 1, x = a;
	while (b) {
		if (b & 1) ans = ans * x % p;
		x = x * x % p;
		b >>= 1;
	}
	return ans;
}
ll C(ll a, ll b) {
	static ll i, ans;
	ans = 1;
	for (i = 1; i <= b; i++) {
		ans = ans * (a - b + i) % p;
		ans = ans * qpow(i, p - 2) % p;
	}
	return ans;
}
ll lucas(ll a, ll b) {
	if (a < p && b < p) return C(a, b);
	return C(a % p, b % p) * lucas(a / p, b / p) % p;
}
