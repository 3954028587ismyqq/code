#include <algorithm>
#include <iostream>
using namespace std;


int n;
int a[1000010];
int f[1000010];
int lst[1000010];
int func(int len) {
	for (int i = 1; i <= n; i++) f[i] = -1;
	lst[0] = 0;
	for (int i = 1; i <= n; i++) {
		if (a[i] <= i && f[lst[i - a[i]]] >= 0 && lst[i - a[i]] + len >= i) {
			f[i] = f[lst[i - a[i]]] + 1;
		}
		if (f[i] >= f[lst[i - 1]]) {
			lst[i] = i;
		} else {
			lst[i] = lst[i - 1];
		}
	}
	return f[n];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	sort(a + 1, a + n + 1);
	int x = func(n);
	int l, r, mid;
	l = 0, r = n + 1;
	while (r - l > 1) {
		mid = (l + r) >> 1;
		if (func(mid) == x) {
			r = mid;
		} else {
			l = mid;
		}
	}
	cout << x << " " << r << endl;
	return 0;
}
