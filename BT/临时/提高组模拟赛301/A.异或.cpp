#include <iostream>
using namespace std;


int ans;
int n, q;
int r, c, l, s;
int a[1010][1010];
int b[1010][1010];
int main() {
	cin >> n >> q;
	while (q--) {
		cin >> r >> c >> l >> s;
		a[r][c] = s;
		if (r + l <= n) {
			a[r + l][c] = -s;
		}
	}
	for (int j = 1; j <= n; j++) {
		for (int i = 1; i <= n; i++) {
			a[i][j] += a[i - 1][j];
			b[i][j] = a[i][j] + min(b[i - 1][j - 1], b[i][j - 1]);
			ans ^= b[i][j];
		}
	}
	for (int i = 1; i <= n + 1; i++) {
		for (int j = 1; j <= n; j++) {
			printf("%2d", b[i][j]);
		}
		printf("\n");
	}
	printf("\n");
	cout << ans << endl;
	return 0;
}
