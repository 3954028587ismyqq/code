#include <iostream>
#include <cstring>
using namespace std;


int c[55];
int n, v, m;
bool f[55][1010];
int main() {
	cin >> n >> v >> m;
	f[0][v] = 1;
	for (int i = 1; i <= n; i++) {
		cin >> c[i];
		for (int k = 0; k <= m; k++) {
			if (k + c[i] <= m) {
				f[i][k] |= f[i - 1][k + c[i]];
			}
			if (k - c[i] >= 0) {
				f[i][k] |= f[i - 1][k - c[i]];
			}
		}
	}
	int ans = -1;
	for (int i = 0; i <= m; i++) {
		if (f[n][i]) ans = i;
	}
	cout << ans << endl;
	return 0;
}
