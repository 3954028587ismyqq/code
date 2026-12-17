#include <iostream>
using namespace std;


int64_t t, n;
int64_t a[300005];
int64_t sum, san, er, x;
int main() {
	cin >> t;
	while (t--) {
		scanf("%d", &n);
		sum = 0;
		for (int i = 1; i <= n; ++i) {
			scanf("%lld", &a[i]);
			sum += a[i];
		}
		san = 0;
		for (int i = 1; i <= n; ++i) {
			if (a[i] >= 3) {
				x = min(a[i] / 3, sum - san >> 2);
				a[i] -= 3 * x;
				sum -= 3 * x;
				san += x;
			}
		}
		er = (sum - san) >> 1;
		for (int i = 1; i <= n; ++i) {
			if (a[i] >= 2) {
				x = min(a[i] >> 1, er);
				sum -= x;
				er -= x;
			}
		}
		cout << sum << endl;
	}
}

