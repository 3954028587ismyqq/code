#include <iostream>
#include <cmath>
using namespace std;


int n, h;
int a[10010];
int maxn, ans, l, r, mid;
bool check(float k) {
	int t = h;
	for (int i = 1; i <= n; i++) {
		int v = ceil(a[i] / k);
		if (v > t) {
			return 0;
		}
		t -= v;
	}
	return 1;
}
int main() {
	cin >> n >> h;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		maxn = max(maxn, a[i]);
	}
	l = 1, r = maxn;
	int ans = 0x3fffffff;
	while (l < r) {
		mid = (l + r) >> 1;
		if (check(mid)) {
			r = mid;
			ans = min(ans, mid);
		} else {
			l = mid + 1;
		}
	}
	cout << ans << endl;
	return 0;
}
