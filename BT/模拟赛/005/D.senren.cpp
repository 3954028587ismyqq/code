#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <cstring>
#include <cmath>
using namespace std;


int t, n, q;
int a[100010];
int minn[100010][20];
int maxx[100010][20];
unordered_set<uint64_t> vis;
unordered_map<uint64_t, int> f;
int dfs(const int& l, const int& r) {
	int id = l << 17 | r;
//	printf("\033[32m%d %d\n\033[0m", l, r);
	if (l == 1 && r == n) return 0;
	if (f[id]) return f[id];
	if (vis.find(id) != vis.end()) return -1;
	vis.insert(id);
	int x, y, k;
	k = log2(r - l + 1);
	x = min(minn[l][k], minn[r - (1 << k) + 1][k]);
	y = max(maxx[l][k], maxx[r - (1 << k) + 1][k]);
	// 记忆化
	f[id] = dfs(x, y);
	return f[id] = (f[id] == -1 ? -1 : f[id] + 1);
}
int main() {
	cin >> t;
	while (t--) {
		f.clear();
		memset(maxx, 0, sizeof(maxx));
		memset(minn, 0x3f, sizeof(minn));
		cin >> n >> q;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			minn[i][0] = a[i];
			maxx[i][0] = a[i];
		}
		for (int j = 1; (1 << j) <= n; j++) {
			for (int i = 1; i + (1 << j) - 1 <= n; i++) {
				minn[i][j] = min(minn[i][j - 1], minn[i + (1 << (j - 1))][j - 1]);
				maxx[i][j] = max(maxx[i][j - 1], maxx[i + (1 << (j - 1))][j - 1]);
			}
		}
		for (int i = 1; i <= q; i++) {
			int l, r;
			cin >> l >> r;
			cout << dfs(l, r) << endl;
			vis.clear();
//			for (auto[a, b] : f) {
//				int x, y;
//				x = a >> 17;
//				y = a - (x << 17);
//				printf("\033[33m(%d %d): %d\n\033[0m", x, y, b);
//			}
		}
	}
	return 0;
}
/*
1
5 6
2 5 4 1 3
4 4
1 5
1 4
3 5
4 5
2 3
*/
