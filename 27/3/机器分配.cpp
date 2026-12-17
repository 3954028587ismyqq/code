#include <iostream>
using namespace std;


int n, m;
int a[20][20];
int sum[20][20];
int v[155][20][20];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
		}
	}
	sum[1][1] = a[1][1];
	v[1][1][1] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			for (int k = j; k >= 0; k--) {
				int t = sum[i - 1][j - k] + a[i][k];
				if (t > sum[i][j]) {
					sum[i][j] = t;
					for (int x = 1; x < i; x++) {
						v[i][j][x] = v[i - 1][j - k][x];
					}
					v[i][j][i] = k;
				}
			}
		}
	}
	cout << sum[n][m] << endl;
	for (int i = 1; i <= n; i++) {
		cout << i << " " << v[n][m][i] << endl;
	}
	return 0;
}
