#include <iostream>
#include <cstdio>
#include <cstring>
#include <queue>
#include <algorithm>
#include<vector>
using namespace std;
const int maxn = 2e5 + 5;
int maxz[maxn * 4];
int h, w, n;
void up(int rt) {
	maxz[rt] = max(maxz[rt << 1], maxz[rt << 1 | 1]);
}
void build(int l, int r, int rt) {
	if (l == r) {
		maxz[rt] = w;
		return;
	}
	int mid = (l + r) >> 1;
	build(l, mid, rt << 1);
	build(mid + 1, r, rt << 1 | 1);
	maxz[rt] = w;
}
bool update(int k, int l, int r, int rt) {
	if (l == r) {
		if (maxz[rt] >= k) {
			maxz[rt] -= k;
			printf("%d\n", l);
			return 1;
		} else return 0;
	}
	int mid = (l + r) >> 1;
	if (maxz[rt << 1] >= k) update(k, l, mid, rt << 1);
	else if (maxz[rt << 1 | 1] >= k) update(k, mid + 1, r, rt << 1 | 1);
	else return 0;
	up(rt);
	return 1;
}
int main() {
	while (scanf("%d%d%d", &h, &w, &n) != EOF) {
		h = min(200000, h);
		build(1, h, 1);
		for (int i = 1; i <= n; i++) {
			int tmp;
			scanf("%d", &tmp);
			if (!update(tmp, 1, h, 1)) printf("-1\n");
		}
	}
}

