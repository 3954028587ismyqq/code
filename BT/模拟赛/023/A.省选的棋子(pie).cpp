#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, k, ans;
int f[410][410];
inline int sum(const int& x1, const int& y1, const int& x2, const int& y2) {
	return f[x2][y2] - f[x1 - 1][y2] - f[x2][y1 - 1] + f[x1 - 1][y1 - 1];
}
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		int x, y;
		cin >> x >> y;
		f[x][y] = 1;
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			f[i][j] += f[i - 1][j] + f[i][j - 1] - f[i - 1][j - 1];
		}
	}
	ans = 0x3fffffff;
	for (int i = 1; i <= n - 1; i++) {
		for (int j = i; j <= n; j++) {
			int l = 1;
			for (int r = 1; r <= n; r++) {
				// 保持总数大于k的最小跨度
				while (l < r && sum(i, l + 1, j, r) >= k) {
					l++;
				}
				if (sum(i, l, j, r) >= k) {
					ans = min(ans, (r - l + 1) * (j - i + 1));
				}
			}
		}
	}
	cout << ans << endl;
	return 0;
}
