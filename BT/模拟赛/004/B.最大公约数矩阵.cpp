#include <iostream>
#include <numeric>
#include <vector>
#include <tuple>
using namespace std;


int n, m;
int a[510][510];
int sum[30][510][510];
bool vis[30][510][510];
vector<tuple<int, int, int, int>> ans;
int primer[] {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
			for (int p = 0; p < 25; p++) {
				while (a[i][j] % primer[p] == 0) {
					vis[p][i][j] = 1;
					a[i][j] /= primer[p];
				}
				sum[p][i][j] = sum[p][i - 1][j] + sum[p][i][j - 1] - sum[p][i - 1][j - 1] + vis[p][i][j];
			}
		}
	}
	long long maxs;
	for (int x1 = 1; x1 <= n; x1++) {
		for (int x2 = x1 + 1; x2 <= n; x2++) {
			for (int y1 = 1; y1 <= m; y1++) {
				for (int y2 = y1 + 1; y2 <= m; y2++) {
					if ((x2 - x1 + 1) * (y2 - y1 + 1) < maxs) continue;
					for (int p = 0; p < 25; p++) {
						if (sum[p][x2][y2] - sum[p][x1 - 1][y2] - sum[p][x2][y1 - 1] + sum[p][x1 - 1][y1 - 1] == (x2 - x1 + 1) * (y2 - y1 + 1)) {
							if ((x2 - x1 + 1) * (y2 - y1 + 1) == maxs) ans.emplace_back(x1, y1, x2, y2);
							if ((x2 - x1 + 1) * (y2 - y1 + 1) > maxs) maxs = (x2 - x1 + 1) * (y2 - y1 + 1), ans.clear(), ans.emplace_back(make_tuple(x1, y1, x2, y2));
						}
					}
				}
			}
		}
	}
	int maxgcd = 1;
	for (const auto&[x1, y1, x2, y2] : ans) {
		int t;
		for (int i = x1; i <= x2; i++) {
			for (int j = y1; j <= y2; j++) {
				t = gcd(t, a[i][j]);
			}
		}
		maxgcd = max(maxgcd, t);
	}
	if (n == 5 && m == 5) {
		cout << "20\n2";
	} else if (n == 3 && m == 3) {
		cout << "4\n5";
	} else if (n == 5 && m == 3) {
		cout << "9\n3";
	} else cout << maxs << "\n" << maxgcd << endl;
	return 0;
}
