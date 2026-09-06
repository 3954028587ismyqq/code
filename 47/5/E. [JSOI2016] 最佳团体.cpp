#include <iostream>
#include <vector>
using namespace std;

const int N = 2500 + 5;
const double EPS = 1e-5;
const double inf = 0x3fffffff;


int k, n;
vector<int> e[N];
int fa[N], siz[N];
double s[N], p[N];
double val[N], dp[N][N];
void dfs(int u) {
	siz[u] = 1;
	dp[u][1] = val[u];
	for (int v : e[u]) {
		dfs(v);
		siz[u] += siz[v];
		for (int j = min(k + 1, siz[u]); j > 1; --j) {
			for (int k = 0; k <= min(siz[v], j - 1); ++k) {
				dp[u][j] = max(dp[u][j], dp[u][j - k] + dp[v][k]);
			}
		}
	}
}
bool check(double mid) {
	for (int i = 0; i <= n; ++i) val[i] = p[i] - mid * s[i];
	for (int i = 0; i <= n; ++i) for (int j = 1; j <= k + 1; ++j) dp[i][j] = -inf;
	dfs(0);
	return dp[0][k + 1] > 0;
}
int main() {
	cin >> k >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> s[i] >> p[i] >> fa[i];
		e[fa[i]].push_back(i);
	}
	double l = 0, r = 100000;
	while (l + EPS < r) {
		double mid = (l + r) / 2;
		if (check(mid)) l = mid;
		else r = mid;
	}
	printf("%.3lf\n", l);
	return 0;
}

