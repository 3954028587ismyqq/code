#include <algorithm>
#include <iostream>
using namespace std;
using ll = int64_t;


ll n, m, ans;
ll a[200010];
ll b[400010];
int main() {
	cin >> n >> m;
	for (ll i = 1; i <= m; i++) {
		cin >> a[i];
		if (i > 1) {
			ll u, v, l1, l2, c;
			u = min(a[i], a[i - 1]);
			v = max(a[i], a[i - 1]);
			l1 = v - u;
			l2 = n - l1;
			c = abs(l1 - l2);
			if (l1 < l2) {
				ans += l1;
				b[u] += c;
				b[v] -= c;
			} else {
				ans += l2;
				b[v] += c;
				b[u + n] -= c;
			}
		}
	}
	for (ll i = 1; i <= 2 * n; i++) b[i] += b[i - 1];
	for (ll i = 1; i <= n; i++) b[i] += b[n + i];
	ans += *min_element(b + 1, b + n + 1);
	cout << ans << endl;
	return 0;
}
/*
3 3
1 3 2
*/
