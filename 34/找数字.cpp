#include <iostream>
using namespace std;


long long n;
int main() {
	while (cin >> n && n) {
		long long m = n;
		while (1) {
			bool f = true;
			long long x = m;
			while (x && f) {
				if (x % 10 >= 2) f = false;
				x /= 10;
			}
			if (f) {
				cout << m << endl;
				break;
			} else {
				m += n;
			}
		}
	}
	return 0;
}
