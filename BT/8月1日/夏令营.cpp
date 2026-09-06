#include <iostream>
#include <algorithm>
using namespace std;


int w, n, l, r, ans;
int a[30010];
int main() {
	cin >> w >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + n + 1);
	l = 1, r = n;
	ans = 0;
	while (l <= r) {
		if (a[l] + a[r] <= w) {
			l++;
			r--;
			ans++;
		} else {
			r--;
			ans++;
		}
	}
	cout << ans << endl;
	return 0;
}
