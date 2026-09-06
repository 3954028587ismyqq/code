#include <iostream>
#include <tuple>
#include <set>
using namespace std;


int ans, n, m;
int fa[2000010];
int find(int x) {
	if (fa[x] == 0) return x;
	else return fa[x] = find(fa[x]);
}
bool add(int x, int y) {
	x = find(x);
	y = find(y);
	if (x != y) {
		fa[x] = y;
		return true;
	}
	return false;
}
int main() {
	cin >> n >> m;
	int x1, y1, x2, y2;
	while (cin >> x1 >> y1 >> x2 >> y2) {
		add(x1 * m + y1, x2 * m + y2);
	}
	for (int i = 1; i <= m; i++) {
		for (int j = 1; j < n; j++) {
			ans += add(j * m + i, (j + 1) * m + i);
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j < m; j++) {
			ans += 2 * add(i * m + j, i * m + j + 1);
		}
	}
	cout << ans << endl;
	return 0;
}
