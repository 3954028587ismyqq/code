#include <iostream>
using namespace std;
using ll = long long;


ll n, a, b, p;
ll C(ll a, ll b);
ll qpow(ll a, ll b);
ll lucas(ll a, ll b);
int main() {
	cin >> n;
	while (n--) {
		cin >> a >> b >> p;
		cout << lucas(a, b) << endl;
	}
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
	static ll i, j, ans;
	ans = 1;
	for (i = 1, j = a; i <= b; i++, j--) {
		ans = ans * j % p;
		ans = ans * qpow(i, p - 2) % p;
	}
	return ans;
}
ll lucas(ll a, ll b) {
	if (a < p && b < p) return C(a, b);
	return C(a % p, b % p) * lucas(a / p, b / p) % p;
}
