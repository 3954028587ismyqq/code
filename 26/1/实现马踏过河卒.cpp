#include <iostream>
using namespace std;


long long dir[9][2] = {{1, 2}, {1, -2}, {2, 1}, {2, -1}, {-1, 2}, {-1, -2}, {-2, 1}, {-2, -1}, {0, 0}};
long long dp[25][25];
int main() {
	long long n, m, cx, cy;
	// n, m 是棋盘大小，cx, cy 是马的位置
	cin >> n >> m >> cx >> cy;
	for (long long i = 0; i < 9; i++) {
		dir[i][0] += cx;
		dir[i][1] += cy;
	}
	dp[0][0] = 1;
//	for(long long i=0;i<9;i++) {
//		cout << dir[i][0] << "," << dir[i][1] << endl;
//	}
//	cout << endl << endl;
//	for (long long i = 0; i <= n; i++) {
//		for (long long j = 0; j <= m; j++) {
//			cout << dp[i][j] << "\t";
//		}
//		cout << endl;
//	}
//	cout << endl;
	for (long long i = 0; i <= n; i++) {
		for (long long j = 0; j <= m; j++) {
			bool f = false;
			for (long long k = 0; k < 9; k++) {
				if (i == dir[k][0] && j == dir[k][1]) {
					f = true;
				}
			}
			if (f) {
				continue;
			}
			if (i == 0 && j == 0) {
				continue;
			} else if (i == 0) {
				dp[i][j] = dp[i][j - 1];
			} else if (j == 0) {
				dp[i][j] = dp[i - 1][j];
			} else {
				dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
			}
//			for (long long i = 0; i <= n; i++) {
//				for (long long j = 0; j <= m; j++) {
//					cout << dp[i][j] << "\t";
//				}
//				cout << endl;
//			}
//			cout << endl;
		}
	}
	cout << dp[n][m] << endl;
	return 0;
}
