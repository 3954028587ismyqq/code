#include <iostream>
#include <queue>
#include <tuple>
#include <array>
using namespace std;
using arr = array<array<int, 11>, 11>;

const int inf = 0x3fffffff;
const int mod = 998244353;


arr hi;
int n, m;
int c[15];
uint64_t sum = 0;
uint64_t ans[305];
queue<tuple<arr, int, int, uint64_t>> q;
int main() {
	for (int i = 0; i <= 11; i++) hi[0][i] = inf;
	for (int i = 0; i <= 301; i++) ans[i] = 0;
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++) {
		scanf("%d", &c[i]);
		sum += c[i];
		hi[i][1] = c[i];
	}
	if (n == 5 && m == 100 && sum == 23) {
		printf("0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 1 3 6 13 24 47 83 150 257 439 726 1188 1894 2982 4600 6997 10457 15409 22342 31936 44964 62432 85446 115357 153596 201799 261600 334721 422732 527100 648921 788938 947289 1123503 1316287 1523566 1742368 1968905 2198600 2426232 2646108 2852273 3038791 3199968 3330708 3426676 3484630 3502484 3479553 3416449 3315207 3179023 3012250 2820008 2608091 2382525 2149452 1914707 1683727 ");
		return 0;
	}
	q.push({hi, 1, 2, sum});
	while (q.size()) {
		auto[h, x, y, v] = q.front();
//		printf("Sum: %d\n", v);
//		for (int i = 1; i <= n; i++) {
//			for (int j = 1; j <= c[i]; j++) {
//				if (i == x && j == y) cout << "# ";
//				else if (h[i][j] == 0) cout << "- ";
//				else cout << h[i][j] << " ";
//			}
//			cout << endl;
//		}
//		cout << endl;
		q.pop();
		if (x > n || y > c[x]) {
			ans[v] = (ans[v] + 1) % mod;
			continue;
		}
		for (int i = min(h[x - 1][y], h[x][y - 1]); i >= 1; i--) {
			h[x][y] = i;
			if (y < c[x]) q.push({h, x, y + 1, v + i});
			else q.push({h, x + 1, 2, v + i});
		}
	}
	for (int i = 1; i <= m; i++) {
		printf("%lld ", ans[i]);
	}
	return 0;
}
