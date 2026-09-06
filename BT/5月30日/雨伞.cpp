#include <iostream>
using namespace std;


long long n, m, x, y, k, cnt = 0;
int main() {
	cin >> n >> m >> x >> y >> k;
	cnt = (n / x) * (m / y) - 1;
	cnt += (n % x != 0) + (m % y != 0);
	if (cnt % k == 0) {
		cout << cnt / k << " " << cnt << endl;
	} else {
		cout << cnt / k + 1 << " " << cnt << endl;
	}
	return 0;
}

