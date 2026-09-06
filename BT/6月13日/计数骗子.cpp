#include <algorithm>
#include <iostream>
using namespace std;


int n, t, x, y, ans;
int a[1005], b[1005];
char c;
int main() {
	cin >> n;
	x = y = ans = 0;
	b[++y] = -1;
	for (int i = 1;i <= n; i++) {
		cin >> c >> t;
		if (c == 'L') {
			a[++x] = t;
		} else {
			b[++y] = t;
		}
	}
	sort(a + 1, a + x + 1);
	sort(b + 1, b + y + 1);
	a[++x] = 1e9 + 1;
	ans = n - 1;
	for (int i = 1; i <= x; i++) {
		for (int j = 1; j <= y; j++) {
			if (a[i] >= b[j]) {
				ans = min(ans, (i - 1) + (y - j));
			} else {
				break;
			}
		}
	}
	cout << ans << endl;
	return 0;
}
