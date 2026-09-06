#include <iostream>
#include <cmath>
using namespace std;


long long n, q, x, y;
long long maxx[50005][25];
long long minn[50005][25];
long long logg[50005];
int main() {
	cin >> n >> q;
	logg[0] = -1;
	for (long long i = 1; i <= n; i++) {
		cin >> x;
		logg[i] = logg[i >> 1] + 1;
		minn[i][0] = maxx[i][0] = x;
	}
	for (long long j = 1; (1 << j) <= n; j++) {
		for (long long i = 1; i + (1 << j) - 1 <= n; i++) {
			minn[i][j] = min(minn[i][j - 1], minn[i + (1 << (j - 1))][j - 1]);
			maxx[i][j] = max(maxx[i][j - 1], maxx[i + (1 << (j - 1))][j - 1]);
		}
	}
	while (q--) {
		cin >> x >> y;
		long long k = logg[y - x + 1];
		int a = max(maxx[x][k], maxx[y - (1 << k) + 1][k]);
		int b = min(minn[x][k], minn[y - (1 << k) + 1][k]);
		cout << abs(a - b) << endl;
	}
	return 0;
}
