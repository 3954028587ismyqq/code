#include <unordered_map>
#include <iostream>
#include <cstdint>
#include <vector>
using namespace std;

#define swap(bin) ((bin & 10) | ((bin & 1) << 1))
#define getvis(x, y, k) ((x << 18) | (y << 1) | k)
#define geta(x, y) ((x << 17) | y)


int n, m;
vector<int> e[100010];
unordered_map<uint64_t, bool> vis; // 从i到j的k状态是否走过
unordered_map<uint64_t, uint64_t> a; // 从i到j行走指定步数可行
/*
00 : 0 : 都不可行
01 : 1 : 仅奇数步数可行
10 : 2 : 仅偶数步数可行
11 : 3 : 都可行
 */
void dfs(const uint64_t& fa, const uint64_t& u) {
	if (vis[getvis(fa, u, a[geta(fa, u)])]) {
		return;
	}
	vis[getvis(fa, u, a[geta(fa, u)])] = 1;
	vis[getvis(u, fa, a[geta(u, fa)])] = 1;
	for (const uint64_t& v : e[u]) {
		if (v == fa) continue;
		a[geta(u, v)] |= 0b01;
		a[geta(v, u)] |= 0b01;
		vis[getvis(u, v, a[geta(u, v)])] = 1;
		vis[getvis(v, u, a[geta(v, u)])] = 1;
		dfs(u, v);
		a[geta(u, v)] |= swap(a[geta(v, u)]);
		vis[getvis(u, v, a[geta(u, v)])] = 1;
		vis[getvis(v, u, a[geta(v, u)])] = 1;
	}
}
int main() {
	vis.reserve(20000);
	a.reserve(20000);
	scanf("%d %d", &n, &m);
//	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		e[i].reserve(m + 1);
	}
	for (int i = 1; i <= m; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
//		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	int t;
	cin >> t;
	while (t--) {
		int u, v, p, q;
		scanf("%d %d %d %d", &u, &v, &p, &q);
//		cin >> u >> v >> p >> q;
		dfs(0, u);
		if (vis[getvis(u, v, 0b11)]) {
			printf("yes\n");
//			cout << "yes" << endl;
		}else if (p ^ q) {
			printf("%s\n", (vis[getvis(u, v, 0b10)] ? "yes" : "no"));
//			cout << (vis[getvis(u, v, 0b10)] ? "yes" : "no") << endl;
		} else {
			printf("%s\n", (vis[getvis(u, v, 0b01)] ? "yes" : "no"));
//			cout << (vis[getvis(u, v, 0b01)] ? "yes" : "no") << endl;
		}
	}
//	printf("\n\n");
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			for (int k = 0; k <= 3; k++) {
//				if (vis[getvis(i, j, k)]) {
//					printf("vis[%d] ===> vis[%d][%d][%d]\n", getvis(i, j, k), i, j, k);
//				}
//			}
//		}
//	}
	return 0;
}
/*
6 5
1 2
2 3
4 5
5 6
6 4
3
1 2 1 0
3 1 0 1
4 5 1 1

*/
