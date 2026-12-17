#include <iostream>
using namespace std;


bool flag;
int n, t, ans;
int l, r, mid;
int a[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	ans = 0x3fffffff;
	l = 1, r = n;
	while (l <= r) {
		mid = (l + r) >> 1;
		flag = true, t = 0;
		for (int i = 1; i <= n; i++) {
			if (a[i] > mid) {
				if (t) {
					if (t == a[i]) {
						t = 0;
					} else {
						flag = false;
						break;
					}
				} else {
					t = a[i];
				}
			}
		}
		if (flag) {
			ans = min(ans, mid);
			r = mid - 1;
		} else {
			l = mid + 1;
		}
//		cout << mid << " " << flag << endl;
	}
	cout << ans << endl;
	return 0;
}
