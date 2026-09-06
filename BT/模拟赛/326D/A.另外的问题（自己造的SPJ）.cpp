#include <iostream>
using namespace std;


int n, t;
int main() {
	cin >> n;
	if (n & 1) {
		cout << "1\n";
		t = n / 2;
		t = 2 * t * t + 2 * t;
		for (int i = 1; i <= n * n; i++) {
			if (i > n * n - n - t && i <= n * n - n) {
				cout << i + 1 << " ";
			} else if (i == n * n - n + 1) {
				cout << n * n - n - t + 1 << " ";
			} else {
				cout << i << " ";
			}
			if (!(i % n)) {
				cout << "\n";
			}
		}
	} else {
		cout << "0\n";
		for (int i = 1; i <= n * n; i++) {
			cout << i << " ";
			if (!(i % n))cout << "\n";
		}
	}
	return 0;
}
