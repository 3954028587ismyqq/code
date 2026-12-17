#include <algorithm>
#include <iostream>
#include <string>
using namespace std;


long long a, x, y, cnt;
int main() {
	cin >> x >> y;
	cnt = 0;
	a = x * y;
	for (long long i = 2; i * i <= a; i++) {
		if (a % i == 0) {
			long long p, q, gcd, lcm;
			p = i;
			q = a / p;
			gcd = __gcd(p, q);
			lcm = p * q / gcd;
			if (gcd == x && lcm == y) {
				cnt += 2;
				if (p == q) {
					cnt--;
				}
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
/*
3 60
	14
3 30
	8
*/
