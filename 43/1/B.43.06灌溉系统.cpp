#include <iostream>
#include <algorithm>
#include <cstdio>
using namespace std;
const int MAX_N = 2005;
const int MAX_M = 4000005;
int n, m, C;
struct Edge {
	int u, v;
	int len;
} E[MAX_M];
bool cmp (Edge a, Edge b) {
	return a.len < b.len;
}
int fa[MAX_N];
void init() {
	for (int i = 1; i <= n; i++) {
		fa[i] = i;   // 这里需要修改
	}
}
int get(int x) {
	if (x == fa[x]) {
		return x;
	}
	return fa[x] = get(fa[x]);
}
int kruskal(int n, int m) {
	int cnt = 0;
	int sum = 0;
	init();
	sort(E, E + m, cmp);
	for (int i = 0; i < m; i++) {
		int fu = get(E[i].u);
		int fv = get(E[i].v);
		if (fu != fv) {
			fa[fv] = fu;
			cnt++;
			sum += E[i].len;   // 把这条语句移动到合适的位置
		}
	}
	return (cnt == n - 1 ? sum : -1);

}
int x[MAX_N], y[MAX_N];
int main() {
	cin >> n >> C;
	for (int i = 1; i <= n; i++) {
		cin >> x[i] >> y[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			if ((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]) >= C) {
				E[m].u = i;
				E[m].v = j;
				E[m].len = (x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]);
				m++;
			}
		}
	}
	cout << kruskal(n, m) << endl;
	return 0;
}
