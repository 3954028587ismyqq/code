#include <iostream>
using namespace std;
using ll = long long;
const ll p = 1e5 + 3;


ll A(ll, ll);
ll C(ll, ll);
ll qpow(ll, ll);
ll a, b, c, d, k;
ll f[20010], inf[20010];
int main() {
	cin >> a >> b >> c >> d >> k;
	f[0] = inf[0] = 1;
	for (int i = 1; i <= 3000; i++) {
		f[i] = f[i - 1] * i % p;
		inf[i] = inf[i - 1] * qpow(i, p - 2) % p;
	}
	ll res = 0;
	for (int i = 0; i <= b; i++) {
		res += C(b, i) * A(a, i) % p * C(d, k - i) % p * A(a + c - i, k - i) % p;
		res %= p;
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
ll A(ll a, ll b) {
	if (a < b) return 0;
	return f[a] * inf[a - b] % p;
}
ll C(ll a, ll b) {
	if (a < b) return 0;
	return f[a] * inf[b] * inf[a - b] % p;
}
