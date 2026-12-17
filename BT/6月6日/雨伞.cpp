#include <iostream>
using namespace std;


long long n, m, x, y, k, cnt = 0;
int main() {
	cin >> n >> m >> x >> y >> k;
	cnt = (n / x) * (m / y) - 1;
	cout << (cnt + k - 1) / k << " " << cnt << endl;
	return 0;
}
