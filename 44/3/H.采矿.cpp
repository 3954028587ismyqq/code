#include <unordered_map>
#include <algorithm>
#include <iostream>
using namespace std;
using ll = long long;


ll n;
pair<ll, ll> a[100010];
unordered_map<ll, unordered_map<ll, ll>> mp;
int main() {
	scanf("%lld", &n);
	for (ll i = 1; i <= n; i++) {
		auto&[x, y] = a[i];
		scanf("%lld %lld", &x, &y);
		ll k = abs(__gcd(x, y));
		x /= k, y /= k;
		mp[x][y]++;
//		printf("###%d %d\n", x, y);
	}
	for (ll i = 1; i <= n; i++) {
		auto&[x, y] = a[i];
		printf("%lld\n", mp[x][y]);
		mp[x][y] = 0;
	}
	return 0;
}
