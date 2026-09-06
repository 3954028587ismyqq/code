#include <bits/stdc++.h>
using namespace std;


int main() {
	long long n, q;
	cin >> n >> q;
	vector<long long> a(n + 1), b(n + 1);
	for (long long i = 1; i <= n; i++) a[i] = b[i] = n;
	long long black = (n - 2) * (n - 2);
	long long h, w;
	h = w = n;
	while (q--) {
		long long t, x;
		cin >> t >> x;
		if (t == 1) {
			if (x < w) {
				for (long long i = x; i < w; i++) {
					b[i] = h;
				}
				w = x;
			}
			black -= b[x] - 2;
		} else {
			if (x < h) {
				for (long long i = x; i < h; i++) {
					a[i] = w;
				}
				h = x;
			}
			black -= a[x] - 2;
		}
	}
	cout << black << endl;
	return 0;
}
