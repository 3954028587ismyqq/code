#include <unordered_map>
#include <iostream>
#include <cstring>
#include <vector>
#include <deque>
using namespace std;
using map = unordered_map<int, int>;
//#define printf(...) ;


int q;
int n, root;
bool vis[500010]; // O(n)
int depth[500010]; // O(n)
vector<int> e[500010]; // O(2n)
vector<int> ask[500010]; // O(2m)
unordered_map<int, int> f; // O(n)
vector<tuple<int, int, int>> asks; // O(m)
vector<tuple<int, int, int>> asks2; // O(m)
unordered_map<int, unordered_map<int, int>> mp; // O(4m): 3m + m
void addAsk(int x, int y) { // O(1)
	ask[x].push_back(y);
	ask[y].push_back(x);
}
int find(int x) { // 均摊O(1)
	if (f[x] == x) return x;
	else return f[x] = find(f[x]);
}
void dfs(int u, int fa) { // O(n + 2m)
	depth[u] = depth[fa] + 1;
	for (int v : e[u]) {
		if (v == fa) continue;
//		printf("u:%d fa:%d  start v:%d\n", u, fa, v);
		dfs(v, u);
	}
	vis[u] = true;
	for (int v : ask[u]) {
		if (vis[v]) {
			int mid = find(v);
			mp[u][v] = mp[v][u] = mid;
//			printf("\t\tu:%d  v:%d\n", u, v);
		}
	}
	f[u] = fa;
}
int main() {
	// 时间O(4n + 2m)
	// 空间O(5n + 8m)
	scanf("%d %d", &n, &q);
	for (int i = 1; i <= n - 1; i++) { // O(n)
		int u, v;
		scanf("%d %d", &u, &v);
		f[u] = u, f[v] = v;
		root ^= v ^ i;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	root ^= n;
//	printf("\033[31mroot: %d\033[0m\n", root);
	for (int i = 1; i <= q; i++) { // O(m)
		int x, y, z;
		scanf("%d %d %d", &x, &y, &z);
		addAsk(x, y);
		addAsk(x, z);
		addAsk(y, z);
		asks.emplace_back(x, y, z);
	}
//	printf("\033[32m");
	dfs(root, 0); // O(n)
//	printf("\n\033[0m");
	for (int i = 1; i <= n; i++) { // O(n)
		f[i] = i;
		vis[i] = 0;
		ask[i].clear();
	}
	for (auto[x, y, z] : asks) { // O(m)
		int xy, xz, yz, point, ans = 0;
		xy = mp[x][y], xz = mp[x][z], yz = mp[y][z];
		point = xy ^ xz ^ yz;
		if (point == xy) {
			ask[z].push_back(point);
			ask[point].push_back(z);
			asks2.emplace_back(abs(depth[point] - depth[x]) + abs(depth[point] - depth[y]), point, z);
		} else if (point == xz) {
			ask[y].push_back(point);
			ask[point].push_back(y);
			asks2.emplace_back(abs(depth[point] - depth[x]) + abs(depth[point] - depth[z]), point, y);
		} else {
			ask[x].push_back(point);
			ask[point].push_back(x);
			asks2.emplace_back(abs(depth[point] - depth[y]) + abs(depth[point] - depth[z]), point, x);
		}
//		printf("point:%d\n\tans = p->x:%d   +   p->y:%d   +   p->z:%d\n", 
//			point, 
//			abs(depth[point] - depth[x]), 
//			abs(depth[point] - depth[y]), 
//			abs(depth[point] - depth[z])
//		);
	}
//	printf("\033[31m");
	dfs(root, 0); // O(n)
//	printf("\n\033[0m");
	for (auto[ans, point, x] : asks2) { // O(m)
		int mid = mp[point][x];
//		printf("auto[%d, %d, %d]\n", ans, point, x);
//		printf("\tmid:%d\t%d   +   %d\n", mid, depth[mid] - depth[x], depth[mid] - depth[point]);
		ans += abs(depth[mid] - depth[x]);
		ans += abs(depth[mid] - depth[point]);
		printf("%d %d\n", point, ans);
	}
	return 0;
}
