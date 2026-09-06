#include <iostream>
#include <deque>
using namespace std;


int n, m, ans;
int w[1010], s[1010], v[1010];
int in[1010], out[1010], vis[1010];
void dfs(int dep, int sum, int m) {
	if (dep > n) {
		ans = min(sum, ans);
		return;
	}
	dfs(dep + 1, sum, m);
	for (int i = in[dep]; i <= out[dep]; i++) if (vis[i]) return;
	vis[in[dep]] = vis[out[dep]] = true;
	dfs(dep + 1, sum + v[dep], min(m - w[dep], s[dep]));
}
int main() {
	cin >> n >> m;
	
	return 0;
}
