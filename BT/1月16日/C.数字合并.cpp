#include <algorithm>
#include <iostream>
using namespace std;


int n, ans;
int l, r, mid;
int a[500010];
int b[500010];
long long cnt;
bool check(int x) {
	cnt = 0;
	for (int i = 1; i <= n; i++) {
		if (i > x && a[i] > cnt) {
			return false;
		}
		cnt += a[i];
	}
	return true;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		b[i] = a[i];
	}
	sort(a + 1, a + n + 1);
	l = 1, r = n, ans = 0;
	while (l <= r) {
		mid = (l + r) >> 1;
		if (check(mid)) {
			ans = mid;
			r = mid - 1;
		} else {
			l = mid + 1;
		}
		cout << ans << endl;
	}
	for (int i = 1; i <= n; i++) {
		cout << (b[i] >= a[ans] ? 'T' : 'N');
	}
	return 0;
}
