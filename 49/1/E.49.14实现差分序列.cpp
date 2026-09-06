#include <iostream>
using namespace std;


int n, q;
int a[110];
int d[110];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		d[i] = a[i] - a[i - 1];
	}
	cin >> q;
	while (q--) {
		int l, r, v;
		cin >> l >> r >> v;
		d[l] += v;
		d[r + 1] -= v;
	}
	for (int i = 1; i <= n; i++) {
		d[i] += d[i - 1];
		cout << d[i] << " ";
	}
	return 0;
}
