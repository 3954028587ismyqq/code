#include <unordered_map>
#include <iostream>
#include <cstdint>
#include <deque>
using namespace std;

#define swap(bin) ((bin & 10) | ((bin & 1) << 1))


int n, m;
deque<int> e[100010];
unordered_map<int, unordered_map<int, unordered_map<int, bool>>> vis; // 从i到j的k状态是否走过
unordered_map<int, unordered_map<int, uint8_t>> a; // 从i到j行走指定步数可行
/*
00 : 0 : 都不可行
01 : 1 : 仅奇数步数可行
10 : 2 : 仅偶数步数可行
11 : 3 : 都可行
*/
void dfs(const int& fa, const int& u) {
	if (vis[fa][u][a[fa][u]]) {
		return;
	}
	vis[fa][u][a[fa][u]] = 1;
	vis[u][fa][a[u][fa]] = 1;
	for (const int& v : e[u]) {
		if (v == fa) continue;
		a[u][v] |= 0b01;
		a[v][u] |= 0b01;
		vis[u][v][a[u][v]] = 1;
		vis[v][u][a[v][u]] = 1;
		dfs(u, v);
		a[u][v] |= swap(a[v][u]);
		vis[u][v][a[u][v]] = 1;
		vis[v][u][a[v][u]] = 1;
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	int t;
	cin >> t;
	while (t--) {
		int u, v, p, q;
		cin >> u >> v >> p >> q;
		dfs(0, u);
		if (vis[u][v][0b11]) {
			cout << "yes" << endl;
		}else if (p ^ q) {
			cout << (vis[u][v][0b10] ? "yes" : "no") << endl;
		} else {
			cout << (vis[u][v][0b01] ? "yes" : "no") << endl;
		}
	}
	printf("\n\n");
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			for (int k = 0; k <= 3; k++) {
				if (vis[i][j][k]) {
					printf("vis[%d][%d][%d]\n", i, j, k);
				}
			}
		}
	}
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
yes
3 1 0 1
no
4 5 1 1
yes


vis[1][2][1]
vis[1][2][3]
vis[2][1][1]
vis[2][3][1]
vis[3][2][1]
vis[3][2][3]
vis[4][5][1]
vis[4][5][3]
vis[4][6][1]
vis[4][6][3]
vis[5][4][1]
vis[6][4][1]

--------------------------------
Process exited after 3.063 seconds with return value 0

Press ANY key to exit...
*/
