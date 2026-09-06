#include <iostream>
#include <cstring>
#include <vector>
#include <tuple>
using namespace std;


int64_t n, q;
int64_t d[100010];
int64_t cnt[100010];
int64_t f[100010][20];
unsigned long long ans;
vector<tuple<int64_t, int64_t, int64_t>> e[100005];
inline void dfs(const int64_t& u) {
	d[u] = d[f[u][0]] + 1;
	for (const auto&[v, a, b] : e[u])  {
		if (v == f[u][0]) continue;
		f[v][0] = u;
		dfs(v);
		cnt[u] += cnt[v];
		if (a * cnt[v] > b) ans += b;
		else ans += a * cnt[v];
	}
}
inline int64_t lca(int64_t x, int64_t y) {
	if (d[x] < d[y]) {
		swap(x, y);
	}
	int64_t k = 0;
	while ((1 << (k + 1)) <= d[x]) k++;
	for (int64_t i = k; i >= 0; i--) {
		if (d[f[x][i]] >= d[y]) {
			x = f[x][i];
		}
	}
	if (x == y) {
		return x;
	}
	for (int64_t i = k; i >= 0; i--) {
		if (f[x][i] != f[y][i]) {
			x = f[x][i];
			y = f[y][i];
		}
	}
	return f[x][0];
}
int main () {
	scanf("%lld", &n);
	for (int64_t i = 1; i <= n - 1; i++)  {
		int64_t u, v, a, b;
		scanf("%lld %lld %lld %lld", &u, &v, &a, &b);
		e[u].emplace_back(v, a, b);
		e[v].emplace_back(u, a, b);
	}
	dfs(1);
	for (int64_t j = 1; (1 << j) <= n; j++) {
		for (int64_t i = 1; i <= n; i++) {
			f[i][j] = f[f[i][j - 1]][j - 1];
		}
	}
	for (int64_t i = 1; i < n; i++) {
		int64_t mid = lca(i, i + 1);
		cnt[i]++, cnt[mid]--;
		cnt[i + 1]++, cnt[mid]--;
	}
	dfs(1);
	printf("%lld", ans);
	return 0;
}
