#include <bits/stdc++.h>
using namespace std;
const int N = 2e5 + 10;
const int INF = 0x3f3f3f3f;
const int mod = 998244353;
int n, m, dfn[N] = {0}, low[N] = {0}, x, y, times = 0, maxn = 1e9;
vector<int>v[N];
stack<int>st;
bool ins[N] = {0};
void dfs(int u) {
	dfn[u] = low[u] = ++times;
	st.push(u);
	ins[u] = 1;
	for (int i = 0; i < v[u].size(); i++) {
		if (!dfn[v[u][i]]) {
			dfs(v[u][i]);
			low[u] = min(low[u], low[v[u][i]]);
		} else if (ins[v[u][i]]) {
			low[u] = min(low[u], low[v[u][i]]);
		}
	}
	if (dfn[u] == low[u]) {
		int sum = 1;
		while (st.top() != u) {
			ins[st.top()] = 0;
			st.pop();
			sum++;
		}
		st.pop();
		ins[u] = 0;
		if (sum != 1)maxn = min(maxn, sum);
	}
}
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		scanf("%d", &x);
		v[x].push_back(i);
	}
	for (int i = 1; i <= n; i++) {
		if (!dfn[i]) {
			dfs(i);
		}
	}
	printf("%d", maxn);
	return 0;
}

