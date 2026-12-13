#include <iostream>
#include <numeric>
#include <cmath>
using namespace std;


int64_t c, t, a, b, ans;
int64_t wrk(int64_t g) {
	int64_t aa = (a + g - 1) / g * g;
	int64_t bb = (b + g - 1) / g * g;
	return aa * bb / g;
}
int main() {
	cin >> c >> t;
	while (t--) {
		cin >> a >> b;
		if (a == b) {
			cout << a << endl;
			continue;
		}
		int64_t m = abs(a - b);
		int64_t ans = 4e18;
		for (int i = 1; i <= m / i; i++) {
			if (m % i == 0) {
				ans = min(ans, wrk(i));
				ans = min(ans, wrk(m / i));
			}
		}
		cout << ans << endl;
	}
	return 0;
}
