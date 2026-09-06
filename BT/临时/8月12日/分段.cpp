#include <iostream>
#include <cmath>
using namespace std;


long long n, m;
long long mid, sum, ans, ans2;
long long a[100010];
int main() {
	cin >> n >> m;
	sum = mid = 0;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
		mid += a[i];
	}
	mid = ceil((double)mid / m);
//	cout << mid << endl;
	for (long long i = 1; i <= n; i++) {
		sum += a[i];
		if (sum >= mid) {
			ans = max(ans, sum);
			sum = 0;
		}
	}
	sum = 0;
	for (long long i = n; i >= 1; i--) {
		sum += a[i];
		if (sum >= mid) {
			ans2 = max(ans2, sum);
			sum = 0;
		}
	}
//	cout << ans << " " << ans2 << endl;
	cout << min(ans, ans2) << endl;
	return 0;
}

/*
6 2
10 10 10 10 10 70
*/
