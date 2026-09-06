#include <iostream>
#include <cmath>
using namespace std;


int n, q, x, y;
int f[6000][5];
int main() {
	cin >> n >> q;
	for (int i = 1; i <= n; i++) {
		cin >> f[i][0];
	}
	for (int j = 1; j <= log2(n); j++) {
		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
			f[i][j] = min(f[i][j - 1], f[i + (1 << (j - 1))][j - 1]);
		}
	}
	while (q--) {
		cin >> x >> y;
		int k = log2(y - x + 1);
		cout << min(f[x][k], f[y - (1 << k) + 1][k]) << endl;
	}
	return 0;
}
