#include <iostream>
using namespace std;
using ll = long long;
const ll mod = 1e9 + 7;



ll qmi(ll a, ll b) {
	static ll ans, x;
	ans = 1, x = a;
	while (b) {
		if (b & 1) ans = ans * x % mod;
		x = x * x % mod;
		b >>= 1;
	}
	return ans;
}
ll n, ans;
int main() {
	ans = 1;
	cin >> n;
	for (int i = 2; i <= 2 * n; i++) ans = ans * i % mod;
	for (int i = 1; i <= n; i++) ans = ans * qmi(i, mod - 2) % mod * qmi(i, mod - 2) % mod;
	cout << ans * qmi(n + 1, mod - 2) % mod << endl;
	return 0;
}
