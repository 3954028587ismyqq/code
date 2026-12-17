#include <algorithm>
#include <iostream>
using namespace std;

const int mod = 1'000'000'007;


int n;
int a[310], b[310];
unsigned long long cnt[495];
unsigned long long dpa[310][310][495];
unsigned long long dpb[310][310][495];
int main() {
	cin >> n;
	dpa[0][0][0] = dpb[0][0][0] = 1;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		for (int j = 0; j <= i; j++) {
			for (int k = 0; k <= 494; k++) {
				if (j == 0) {
					dpa[i][j][k] = dpa[i - 1][j][k];
					continue;
				}
				dpa[i][j][k] = dpa[i - 1][j][k] + dpa[i - 1][j - 1][(k - a[i] + 495) % 495];
				dpa[i][j][k] %= mod;
			}
		}
	}
	//  for (int i = 1; i <= n; i++) {
	//      for (int j = 0; j <= 10; j++) {
	//          cout << dpa[n][i][j] << "\t";
	//      }
	//      cout << "\n";
	//  }
	//  cout << "\n";
	for (int i = 1; i <= n; i++) {
		cin >> b[i];
		for (int j = 0; j <= i; j++) {
			for (int k = 0; k <= 494; k++) {
				if (j == 0) {
					dpb[i][j][k] = dpb[i - 1][j][k];
					continue;
				}
				dpb[i][j][k] = dpb[i - 1][j][k] + dpb[i - 1][j - 1][(k - b[i] + 495) % 495];
				dpb[i][j][k] %= mod;
			}
		}
	}
	//  for (int i = 1; i <= n; i++) {
	//      for (int j = 0; j <= 10; j++) {
	//          cout << dpb[n][i][j] << "\t";
	//      }
	//      cout << "\n";
	//  }
	//  cout << "\n";
	for (int i = 0; i <= n; i++) {
		for (int j = 0; j <= i; j++) {
			for (int k = 0; k <= 494; k++) {
				for (int x = 0; x <= 494; x++) {
					//                  if (i == 0 && j == 0) continue;
					if ((dpa[n][i][k] != 0 || i + k == 0) && (dpb[n][j][x] != 0 || j + x == 0)) {
						cnt[(k + x) % 495] += (dpa[n][i][k] * dpb[n][j][x]) % mod;
						cnt[(k + x) % 495] %= mod;
						//                      printf("dpa[%d][%d]%lld + dpb[%d][%d]%lld ==>> %d\n", i, k, dpa[n][i][k], j, x, dpb[n][j][x], (k + x) % 495);
					}
				}
			}
		}
	}
	for (int i = 0; i < 495; i++) {
		cout << cnt[i] << " ";
	}
	cout << endl;
	return 0;
}
