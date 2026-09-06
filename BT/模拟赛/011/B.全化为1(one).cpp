#include <algorithm>
#include <iostream>
using namespace std;


int64_t ans;
int64_t n, m;
int64_t l, r, mid;
int64_t a[100010];
inline bool check(int64_t x) {
	int64_t tot = 0;
	for (int64_t i = 1; i <= m; i++) {
		if (tot + x < a[i]) return false;
		else tot = min(tot + 1, a[i]) + x - 1;
	}
	return tot >= n;
}
int main() {
	cin >> n >> m;
	if (m == 1) {
		cout << n;
		return 0;
	}
	for (int64_t i = 1; i <= m; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + m + 1);
	l = 1, r = n;
	ans = INT64_MAX;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (check(mid)) {
			ans = min(ans, mid);
			r = mid - 1;
		} else {
			l = mid + 1;
		}
//		printf("%d   %d %d\n", mid, l, r);
	}
	cout << ans << endl;
	return 0;
}
/*
9 3
6 7 9

0 0 0 0 0 # # 0 #
*/
