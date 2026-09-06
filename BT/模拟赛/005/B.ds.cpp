#include <iostream>
#include <bitset>
using namespace std;


int t, n, a, s;
bitset<2000010> f;
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		f.reset();
		f[0] = 1, s = 0;
		for (int i = 1; i <= n; i++) {
			cin >> a;
			s += a;
			f |= f << a;
		}
		for (int i = (s + 1) / 2; i <= s; i++) {
			if (f[i]) {
				cout << i << "\n";
				break;
			}
		}
	}
	return 0;
}
