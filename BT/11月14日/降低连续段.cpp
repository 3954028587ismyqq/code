#include <bits/stdc++.h>
using namespace std;

long long a[100005], l = 1000, r = 2e7, mid, ans, sum[100005], cur;
int n;
bool check(long long x) {
	sum[n + 1] = 1145141919810;
	cur = 0;
	for (int i = n; i > 0; i--) sum[i] = min(sum[i + 1], (cur += a[i] - x));
	cur = 0;
	for (int i = 1; i < n; i++)
		if ((cur += a[i] - x) + sum[i + 1] <= 0) return true;
	return false;
}
signed main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i], a[i] *= 1000;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (check(mid)) ans = mid, r = mid - 1;
		else l = mid + 1;
	}
	double res = ans / 1000.0;
	cout << fixed << setprecision(2) << res << endl;
	return 0;
}

