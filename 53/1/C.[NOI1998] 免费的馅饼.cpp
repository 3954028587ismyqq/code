#include <algorithm>
#include <iostream>
using namespace std;

const int inf = 0x3f3f3f3f;


int n, m, s;
int t, w, ans;
int f[100010];
int b[100010];
int tr[100010];
struct node {
	int x, y, t, p, v;
	bool operator < (const node &t) const {
		if (x == t.x)
			return y > t.y;
		return x < t.x;
	}
} a[100010];
int query(int x) {
	int ans = 0;
	while (x) {
		ans = max(ans, tr[x]);
		x -= x & (-x);
	}
	return ans;
}
void update(int x, int k) {
	while (x <= n + 1) {
		tr[x] = max(tr[x], k);
		x += x & (-x);
	}
}
int main() {
	scanf("%d%d", &w, &n);
	a[0].x = a[0].y = a[0].t = -inf;
	for (int i = 1; i <= n; ++ i) {
		scanf("%d%d%d", &a[i].t, &a[i].p, &a[i].v);
		a[i].x = 2 * a[i].t + a[i].p;
		a[i].y = 2 * a[i].t - a[i].p;
	}
	sort(a, a + 1 + n);
	for (int i = 0; i <= n; i++) {
		b[i] = a[i].y;
	}
	sort(b, b + 1 + n);
	for (int i = 0; i <= n; ++ i)
		a[i].y = lower_bound(b, b + 1 + n, a[i].y) - b + 1;
	for (int i = 1; i <= n; ++ i) {
		f[i] = query(a[i].y) + a[i].v;
		update(a[i].y, f[i]);
	}
	for (int i = 1; i <= n; ++ i) {
		ans = max(ans, f[i]);
	}
	cout << ans << endl;
	return 0;
}

