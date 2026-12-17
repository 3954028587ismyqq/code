#include <iostream>
using namespace std;


int n, c;
int b[200];
int a[200];
int l[200];
int r[200];
string s[200];
int64_t ans = 0;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> b[i] >> a[i] >> s[i];
		c += b[i];
		ans += a[i];
		l[i] = l[i - 1] + a[i];
	}
	for (int i = n; i >= 1; i--) {
		r[i] = r[i + 1] + a[i];
	}
	c /= 2;
	for (int i = 1; i <= n; i++) {
		c -= b[i];
		if (c <= 0) {
			cout << ans << " " << s[i] << endl;
			return 0;
		}
		ans += l[i] * (a[i] - a[i - 1]);
		ans -= r[i + 1] * (a[i] - a[i - 1]);
	}
	return 0;
}
