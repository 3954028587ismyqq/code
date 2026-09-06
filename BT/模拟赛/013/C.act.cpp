#include <algorithm>
#include <iostream>
using namespace std;

const int mod = 998244353;


int n, x, y;
int f[21][100010];
int sum[21][100010];
int main() {
	cin >> n >> x >> y;
	f[0][0] = 1;
	fill_n(sum[0], x + 1, 1);
	for (int i = 1; i <= 20; i++) {
		for (int j = 1; j <= x; j++) {
			f[i][j] = sum[i - 1][j / 2];
			if (j > n) f[i][j] = (f[i][j] - sum[i - 1][j - n - 1] + mod) % mod;
			if (j - j / 2 <= y && y <= j) f[i][j] = (f[i][j] - f[i - 1][j - y] + mod) % mod;
			sum[i][j] = (sum[i][j - 1] + f[i][j]) % mod;
		}
	}
	int ans = 0;
	for (int i = 1; i <= 20; i++) ans = (ans + f[i][x]) % mod;
	printf("%d", ans);
	return 0;
}
