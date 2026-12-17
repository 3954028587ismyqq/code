#include <iostream>
using namespace std;


int n, k;
int f[5010][5010];
int main() {
	cin >> n >> k;
	f[0][0] = 1;
	f[1][0] = 1;
	f[2][0] = 1;
	f[2][1] = 1;
	for (int i = 3; i <= n; i++) {
		for (int j = 0; j <= k; j++) {
			for (int k = 0; k <= min(i - 1, j); k++) {
				f[i][j] += f[i - 1][j - k];
				f[i][j] %= 10000;
			}
		}
	}
	cout << f[n][k] << endl;
	return 0;
}
