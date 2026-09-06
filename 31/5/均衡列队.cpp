#include <iostream>
#include <cmath>
using namespace std;


int n, m, x, y;
int maxx[50005][25];
int minn[50005][25];
int logg[50005];
int main() {
	cin >> n >> m;
	logg[0] = -1;
	for (int i = 1; i <= n; i++) {
		cin >> x;
		logg[i] = logg[i >> 1] + 1;
		minn[i][0] = maxx[i][0] = x;
	}
	for (int j = 1; (1 << j) <= n; j++) {
		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
			minn[i][j] = min(minn[i][j - 1], minn[i + (1 << (j - 1))][j - 1]);
			maxx[i][j] = max(maxx[i][j - 1], maxx[i + (1 << (j - 1))][j - 1]);
		}
	}
//	cout << "minn:" << endl;
//	for (int j = 1; (1 << j) <= n; j++) {
//		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
//			cout << minn[i][j] << " ";
//		}
//		cout << endl;
//	}
//	cout << endl;
//	cout << "maxx:" << endl;
//	for (int j = 1; (1 << j) <= n; j++) {
//		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
//			cout << maxx[i][j] << " ";
//		}
//		cout << endl;
//	}
//	cout << endl;
	for (int i = 1; i <= m; i++) {
		cin >> x >> y;
		int k = logg[y - x + 1];
		int a = max(maxx[x][k], maxx[y - (1 << k) + 1][k]);
		int b = min(minn[x][k], minn[y - (1 << k) + 1][k]);
		cout << abs(a + b) << endl;
	}
	return 0;
}
