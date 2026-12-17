#include <iostream>
using namespace std;


int ans;
int n, s, d;
int a[100010];
int c[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		c[a[i]]++;
	}
	d = 1, s = c[0];
	while (s) {
		ans += s;
		s = min(s, c[d]);
		d++;
	}
	cout << ans << endl;
	return 0;
}
