#include <iostream>
using namespace std;


int n;
int a[100010];
int c[100010];
int ans[100010];
int lowbit(int x) {
	return x & (-x);
}
void update(int x, int v) {
	while (x <= n) {
		c[x] += v;
		x += lowbit(x);
	}
}
int query(int x) {
	int ret = 0;
	while (x) {
		ret += c[x];
		x -= lowbit(x);
	}
	return ret;
}
int main() {
	scanf("%d", &n);
	update(1, 1);
	for (int i = 2; i <= n; i++) {
		scanf("%d", &a[i]);
		update(i, 1);
	}
	for (int i = n; i >= 1; i--) {
		int l, r, mid;
		l = 1, r = n;
		while (l < r) {
			mid = (l + r) >> 1;
			if (a[i] + 1 <= query(mid)) {
				r = mid;
			} else {
				l = mid + 1;
			}
		}
		ans[i] = l;
		update(l, -1);
	}
	for (int i = 1; i <= n; i++) {
		printf("%d\n", ans[i]);
	}
	return 0;
}
