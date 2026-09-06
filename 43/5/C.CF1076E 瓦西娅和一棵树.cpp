#include <iostream>
#include <vector>
using namespace std;


long long n, m, x, y, v, d;
long long c[300010];
long long ans[300010];
struct node {
	long long D, K;
};
vector<long long> e[300010];
vector<node> vt[300010];
void dfs(long long u, long long fa, long long dep, long long w) {
	for (long long i = 0; i < vt[u].size(); i++) {
		long long k = vt[u][i].K, d = vt[u][i].D;
		c[dep] += k;
		c[min(n + 1, dep + d + 1)] -= k;
	}
	w += c[dep];
	ans[u] = w;
	for (long long i = 0; i < e[u].size(); i++) {
		long long nxt = e[u][i];
		if (nxt != fa) {
			dfs(nxt, u, dep + 1, w);
		}
	}
	for (long long i = 0; i < vt[u].size(); i++) {
		long long k = vt[u][i].K, d = vt[u][i].D;
		c[dep] -= k;
		c[min(n + 1, dep + d + 1)] += k;
	}
}
int main() {
	cin >> n;
	for (long long i = 1; i < n; i++) {
		cin >> x >> y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	cin >> m;
	for (long long i = 1; i <= m; i++) {
		cin >> v >> d >> x;
		vt[v].push_back({d, x});
	}
	dfs(1, 0, 1, 0);
	for (long long i = 1; i <= n; i++) {
		cout << ans[i] << " ";
	}
	cout << endl;
	return 0;
}

