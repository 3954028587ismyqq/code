#include <iostream>
#include <cstring>
using namespace std;


bool flag;
int root, n, m;
int vis_true;
int vis[300010];
char str[300010];
bool isw[300010];
int ans, tot, len;
int trie[300010][26];
inline void insert() {
	scanf("%s", str);
	int len = strlen(str), pos = 0;
	for (int i = 0; i < len; ++i) {
		if (!trie[pos][str[i] - 'a']) trie[pos][str[i] - 'a'] = ++tot;
		pos = trie[pos][str[i] - 'a'];
	}
	isw[pos] = true;
}
inline void dfs(const int& u, const int& length, const bool& change) {
	if (flag) return;
	if (length == len && isw[u] && !change) return flag = true, void();
	if (length == len && isw[u] && change) return (vis[u] != vis_true ? (vis[u] = vis_true, ans++) : vis[u] = vis_true), void();
	int ch = str[length] - 'a';
	if (!change) {
		if (length < len) dfs(u, length + 1, true);
		for (int i = 0; i < 26; ++i) {
			if (!trie[u][i]) continue;
			dfs(trie[u][i], length, true);
			if (i != ch) dfs(trie[u][i], length + 1, true);
		}
	}
	if (length >= len) return;
	if (trie[u][ch]) dfs(trie[u][ch], length + 1, change);
}
inline void solve() {
	scanf("%s", str);
	len = strlen(str);
	flag = false;
	ans = 0;
	vis_true++;
	dfs(0, 0, false);
	if (flag) printf("-1\n");
	else printf("%d\n", ans);
}
signed main() {
	scanf("%d %d", &n, &m);
	for (int i = 1; i <= n; ++i) insert();
	for (int i = 1; i <= m; ++i) solve();
	return 0;
}

