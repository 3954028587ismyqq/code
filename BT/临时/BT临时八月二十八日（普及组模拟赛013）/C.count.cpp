#include <cstdio>
#include <cassert>
#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;


const int mod = 1000000007;
int n;
pair<int, int> p[6005];
int f[6005][2];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		auto& [x, y] = p[i];
		cin >> x >> y;
	}
	sort(p + 1, p + n + 1, less<pair<int, int>>{});
	for (int i = 2; i <= n; i++) {
		f[i][0] = f[i][1] = 1;
		for (int j = i - 1; j >= 1; j--) {
			if (p[j].second > p[i].second) {
				f[i][1] = (f[i][1] + f[j][0]) % mod;
			} else {
				f[i][0] = (f[j][1] + f[i][0]) % mod;
			}
		}
	}
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		ans = (ans + f[i][0]) % mod;
		ans = (ans + f[i][1]) % mod;
	}
	ans = (ans - n + mod) % mod;
	cout << ans << endl;
	return 0;
}

