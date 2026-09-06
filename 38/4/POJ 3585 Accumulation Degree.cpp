#include<cstring>
#include<iostream>
#include<algorithm>
using namespace std;


struct p {
	int v, l, nex;
} ee[400010];
int head[200010], top;
int t, n, ans;
int dp[200010][2], in[200010];
void add(int u, int v, int l) {
	ee[++top] = (p) {
		v, l, head[u]
	};
	head[u] = top;
	ee[++top] = (p) {
		u, l, head[v]
	};
	head[v] = top;
}

void GetTreeLen(int x, int fa) {
	dp[x][0] = 0;
	for (int i = head[x]; i; i = ee[i].nex) {
		int y = ee[i].v, l = ee[i].l;
		if (y == fa) continue;
		GetTreeLen(y, x);
		if (in[y] == 1) {
			dp[x][0] += l;
			continue;
		}
		dp[x][0] += min(l, dp[y][0]);
	}
}

void dfs(int x, int fa) {
	for (int i = head[x]; i != 0; i = ee[i].nex) {
		int y = ee[i].v, l = ee[i].l;
		if (y == fa) continue;
		if (in[x] == 1) {
			dp[y][1] = dp[y][0] + l;
		} else {
			dp[y][1] = dp[y][0] + min(l, dp[x][1] - min(dp[y][0], l));
		}
		dfs(y, x);
	}
}
int main() {
	cin >> t;
	while (t--) {
		memset(in, 0, sizeof(in));
		memset(head, 0, sizeof(head));
		top = 0;
		cin >> n;
		for (int i = 1; i <= n - 1; ++i) {
			int x, y, w;
			cin >> x >> y >> w;
			add(x, y, w);
			in[x]++;
			in[y]++;
		}
		GetTreeLen(1, 1);
		dp[1][1] = dp[1][0];
		dfs(1, 1);
		ans = 0;
		for (int i = 1; i <= n; ++i) {
			ans = max(ans, dp[i][1]);
		}
		cout << ans << endl;
	}
}

