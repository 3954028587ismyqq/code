#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;
using edge = tuple<int, int, int>;


int n, m;
int fa[40010];
vector<edge> e;
int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
bool check(int x, int y) {
	x = find(x);
	y = find(y);
	return x == y;
}
void vnion(int x, int y) {
	x = find(x);
	y = find(y);
	if (x != y) fa[x] = y;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= 2 * n; i++) {
		fa[i] = i;
	}
	for (int i = 1; i<= m; i++) {
		int u, v, w;
		cin >> u >> v >> w;
		e.emplace_back(w, u, v);
	}
	sort(e.rbegin(), e.rend());
	int i = 1;
	for (auto&[w, u, v] : e) {
		// u, v不能共存
		vnion(u, v + n);
		vnion(v, u + n);
//		printf("Step%d: %d\n", i++, w);
//		for (int i = 1; i <= n; i++) {
//			cout << i << " " << fa[i] << endl;
//			cout << i + n << " " << fa[i + n] << endl;
//		}
//		printf("\n");
		if (check(u, u + n) || check(v, v + n)) {
//			printf("Step!!!!!\n");
//			for (int i = 1; i <= n; i++) {
//				cout << i << " " << fa[i] << endl;
//				cout << i + n << " " << fa[i + n] << endl;
//			}
//			printf("\n");
			// 一个人要同时在与不在说明做不到二分
			cout << w << endl;
			return 0;
		}
	}
	cout << 0 << endl;
	return 0;
}
/*
4 6
1 3 9048
4 1 6899
3 2 6744
1 6 5793
3 4 3169
3 6 2360
 */
