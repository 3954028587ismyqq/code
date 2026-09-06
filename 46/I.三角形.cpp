#include <iostream>
using namespace std;
using ll = long long;


ll a, b, c, l, ans;
ll f(ll a, ll b, ll c) {
	ll ans = 0, x;
	for (int i = 0; i <= l; i++) {
		x = min(c - a - b + i, l - i);
		if (x < 0) continue;
		ans += (x + 1) * (x + 2) / 2;
	}
	return ans;
}
int main() {
	cin >> a >> b >> c >> l;
	ans = (l + 1) * (l + 2) * (l + 3) / 6;
	ans -= f(a, b, c) + f(b, c, a) + f(c, a, b);
	cout << ans << endl;
	return 0;
}
