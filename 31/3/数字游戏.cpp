#include <iostream>
using namespace std;


const long long inf = 0x3fffffff;
long long mod(long long x) {
	return (x % 10 + 10) % 10;
}
long long n, m;
long long a[105], sum[105];
long long f[10][110][110];
long long g[10][110][110];
long long maxn = -inf, minn = inf;
int main() {
	cin >> n >> m;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
		a[i + n] = a[i];
	}
	for (long long i = 1; i <= 2 * n; i++) {
		sum[i] = sum[i - 1] + a[i];
	}
	for (long long i = 1; i <= 2 * n; i++) {
		for (long long j = 1; j <= 2 * n; j++) {
			f[1][i][j] = g[1][i][j] = mod(sum[j] - sum[i - 1]);
		}
	}
	for (long long k = 2; k <= m; k++) {
		for (long long i = 1; i <= 2 * n; i++) {
			for (long long j = i; j <= 2 * n; j++) {
				f[k][i][j] = -inf;
				g[k][i][j] = inf;
				for (long long t = i; t < j; t++) {
					f[k][i][j] = max(f[k][i][j], mod(sum[j] - sum[t]) * f[k - 1][i][t]);
					g[k][i][j] = min(g[k][i][j], mod(sum[j] - sum[t]) * g[k - 1][i][t]);
				}
			}
		}
	}
	for (long long i = 1; i <= n; i++) {
		maxn = max(maxn, f[m][i][i + n - 1]);
		minn = min(minn, g[m][i][i + n - 1]);
	}
	minn = max(minn, (long long)0);
	cout << minn << endl << maxn << endl;
	return 0;
}
