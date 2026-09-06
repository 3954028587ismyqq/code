#include <iostream>
#include <algorithm>
using namespace std;


int n, m;
int x, y;
int cnt = 0;
int ans = 0;
int fa[40010];
struct node {
	int x, y, v;
} a[100010];
bool cmp(node x, node y) {
	return x.v < y.v;
}
int find(int x) {
	if (fa[x] == x) {
		return x;
	}
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
	for (int i = 1; i <= m; i++){
		cin >> a[i].x >> a[i].y >> a[i].v;
	}
	sort(a + 1, a + m + 1, cmp);
	for (int i = 1; i <= m; i++) {
		x = find(a[i].x);
		y = find(a[i].y);
		if (x != y) {
			fa[y] = x;
			ans = a[i].v;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (find(i) == i) {
			cnt++;
		}
	}
	if (cnt >= 2) {
		cout << -1 << endl;
	} else {
		cout << ans << endl;
	}
	return 0;
}

