#include<bits/stdc++.h>
using namespace std;


long long n, k, d, ans;
long long x;
int main() {
	cin >> n >> k;
	cin >> d;
	if (n == 1) {
		cout << 1 + k << endl;
		return 0;
	}
	ans = 1 + k;
	for (long long i = 2; i <= n; i++) {
		cin >> x;
		if ((x - d) <= k) {
			ans += (x - d);
		} else {
			ans += (1 + k);
		}
		d = x;
	}
	cout << ans << endl;
	return 0;
}
