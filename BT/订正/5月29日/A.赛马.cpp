#include <algorithm>
#include <iostream>
using namespace std;


int n, cnt;
int a[200010];
int b[200010];
int l, r, x, y;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cin >> b[i];
	sort(a + 1, a + n + 1);
	sort(b + 1, b + n + 1);
	l = x = 1, r = y = n;
	while (n --> 0) {
		if (a[r] > b[y]) {
			cnt++;
			r--;
			y--;
		} else if (a[r] < b[y]) {
			cnt--;
			l++;
			y--;
		} else if (a[r] == b[y]) {
			if (a[l] > b[x]) {
				cnt++;
				l++;
				x++;
			} else {
				cnt--;
				l++;
				y--;
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
