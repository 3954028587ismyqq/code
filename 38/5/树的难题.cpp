#include<cstdio>
#include<cstring>
#include<algorithm>
#include <cmath>
using namespace std;


#define INF 0x3f3f3f3f3f3f3f3f
struct Edge {
	int v, next;
	long long w;
} edge[300005 << 1];
int head[300005], cnt, n, m, a[300005];
long long f[300005][2][3], h[2][3];

void up(long long &a, long long b) {
	if (a > b) a = b;
}

int fix(int a, int b) {
	return min(2, a + b);
}

void add_edge(int u, int v, long long w) {
	edge[cnt].v = v;
	edge[cnt].w = w;
	edge[cnt].next = head[u];
	head[u] = cnt++;
}

void dfs(int x, int fa) {
	int i, j;
	for (int A = 0; A <= 1; A++) {
		for (int B = 0; B <= 2; B++) {
			f[x][A][B] = INF;
		}
	}
	f[x][0][0] = 0;
	for (i = head[x]; i != -1; i = edge[i].next) {
		int v = edge[i].v;
		if (v == fa) continue;
		dfs(v, x);
		for (int A = 0; A <= 1; A++) {
			for (int B = 0; B <= 2; B++) {
				h[A][B] = INF;
			}
		}
		for (int A = 0; A <= 1; A++) {
			for (int B = 0; B <= 2; B++) {
				if (f[x][A][B] != INF) {
					for (int C = 0; C <= 1; C++) {
						for (int D = 0; D <= 2; D++) {
							if (f[v][C][D] != INF) {
								up(h[A | C][fix(B, D)], f[x][A][B] + f[v][C][D]);
								if (!C || D < 2) {
									up(h[A][B], f[x][A][B] + f[v][C][D] + edge[i].w);
								}
							}
						}
					}
				}
			}
		}
		for (int A = 0; A <= 1; A++) {
			for (int B = 0; B <= 2; B++) {
				f[x][A][B] = h[A][B];
			}
		}
	}
	for (int A = 0; A <= 1; A++) {
		for (int B = 0; B <= 2; B++) {
			h[A][B] = INF;
		}
	}
	for (int A = 0; A <= 1; A++) {
		for (int B = 0; B <= 2; B++) {
			if (f[x][A][B] != INF) {
				up(h[A | !a[x]][fix(B, a[x] == 1)], f[x][A][B]);
			}
		}
	}
	for (int A = 0; A <= 1; A++) {
		for (int B = 0; B <= 2; B++) {
			f[x][A][B] = h[A][B];
		}
	}
}
int main() {
	int i, j, t, u, v;
	long long w;
	long long ans;
	for (scanf("%d", &t); t--; printf("%lld\n", ans)) {
		scanf("%d", &n);
		ans = INF;
		cnt = 0;
		for (i = 1; i <= n; i++) {
			scanf("%d", &a[i]);
			head[i] = -1;
		}
		for (i = 1; i < n; i++) {
			scanf("%d%d%lld", &u, &v, &w);
			add_edge(u, v, w);
			add_edge(v, u, w);
		}
		dfs(1, 0);
		for (int A = 0; A <= 1; A++) {
			for (int B = 0; B <= 2; B++) {
				if (!A || B < 2) {
					up(ans, h[A][B]);
				}
			}
		}
	}
}

