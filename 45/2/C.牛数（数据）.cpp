#include <iostream>
using namespace std;


uint64_t t, x, cnt;
int main() {
	cin >> t;
	while (t--) {
		cin >> x;
		cnt = 0;
		for (int i = 2; i <= x / i; i++) {
			while (x % i == 0) {
				cnt++;
				x /= i;
			}
		}
		if (x > 1) cnt++;
		cout << (cnt >= 4 ? "cow" : "no") << "\n";
	}
	return 0;
}
