#include <iostream>
using namespace std;


int p, e, i, d, m, ans, t;
int main() {
	while (t++, cin >> p >> e >> i >> d && d != -1) {
		//逆2    19    6
		m = 23 * 28 * 33;
		p %= 23, e %= 28, i %= 33;
		ans = 0;
		ans = (ans + p * 28 * 33 * 6 % m + m) % m;
		ans = (ans + e * 23 * 33 * 19 % m + m) % m;
		ans = (ans + i * 23 * 28 * 2 % m + m) % m;
		ans = (ans - d + m) % m;
		if (ans <= 0) ans += m;
		printf("Case %d: the next triple peak occurs in %d days.\n", t, ans);
	}
	return 0;
}
