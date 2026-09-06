#include <algorithm>
#include <iostream>
using namespace std;


long long n, ans;
long long a[25], b[25], c[25];
int main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (long long i = 1; i <= n; i++) {
		cin >> b[i];
	}
	sort(a + 1, a + n + 1);
	sort(b + 1, b + n + 1);
	for (long long i = 1; i <= n; i++) {
		c[i] = upper_bound(a + 1, a + n + 1, b[i]) - a - 1;
	}
	ans = 1;
	for (long long i = 1; i <= n; i++) {
		ans *= c[i] - (i - 1);
	}
	cout << ans << endl;
	return 0;
}

