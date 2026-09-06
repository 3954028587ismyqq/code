#include <iostream>
using namespace std;


long long n, m, l, r, mid;
int main() {
//	freopen("ex.in", "r", stdin);
//	freopen("test.out", "w", stdout);
	cin >> n >> m;
	mid = (n >> 1) + 1;
	for (int i = 1; i <= m; i++) {
		cin >> l >> r;
		if (l <= mid && mid <= r) {
//			cout << "mid in" << endl;
			cout << n % mid << endl;
		} else if (mid < l) {
//			cout << "mid right" << endl;
			cout << n % l << endl;
		} else {
//			cout << "mid left" << endl;
			while (l <= r) {
				if (n % r == 0) r--;
				else {
					cout << n % r << endl;
					break;
				}
			}
			if (r < l) cout << 0 << endl;
		}
	}
	return 0;
}
