#include <iostream>
#include <numeric>
using namespace std;


int n;
int a0, a1;
int b0, b1;
int x, y, ans;
int main() {
	cin >> n;
	while (n--) {
		ans = 0;
		cin >> a0 >> a1 >> b0 >> b1;
		for (int x = 1; x <= b1 / x; x++) {
			if (b1 % x == 0) {
				if (x % a1 == 0 && gcd(x, a0) == a1 && lcm(x, b0) == b1) {
					ans++;
				}
				y = b1 / x;
				if (x == y) continue;
				if (y % a1 == 0 && gcd(y, a0) == a1 && lcm(y, b0) == b1) {
					ans++;
				}
			}
		}
		cout << ans << endl;
	}
	return 0;
}
