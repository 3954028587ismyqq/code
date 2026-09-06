#include<iostream>
#include<algorithm>
using namespace std;


int n, q;
int ml[400010];
int mr[400010];
int len[400010];
int sum[400010];
int tag[400010];
void pushup(int rt) {
	if (sum[rt << 1] == len[rt << 1])
		ml[rt] = sum[rt << 1] + ml[rt << 1 | 1];
	else
		ml[rt] = ml[rt << 1];
	if (sum[rt << 1 | 1] == len[rt << 1 | 1])
		mr[rt] = sum[rt << 1 | 1] + mr[rt << 1];
	else
		mr[rt] = mr[rt << 1 | 1];
	sum[rt] = max(max(sum[rt << 1], sum[rt << 1 | 1]), mr[rt << 1] + ml[rt << 1 | 1]);
	return;
}
void pushdown(int rt) {
	if (tag[rt] == 0) return;
	if (tag[rt] == 1) {
		tag[rt << 1] = tag[rt << 1 | 1] = 1;
		sum[rt << 1] = ml[rt << 1] = mr[rt << 1] = 0;
		sum[rt << 1 | 1] = ml[rt << 1 | 1] = mr[rt << 1 | 1] = 0;
	}
	if (tag[rt] == 2) {
		tag[rt << 1] = tag[rt << 1 | 1] = 2;
		sum[rt << 1] = ml[rt << 1] = mr[rt << 1] = len[rt << 1];
		sum[rt << 1 | 1] = ml[rt << 1 | 1] = mr[rt << 1 | 1] = len[rt << 1 | 1];
	}
	tag[rt] = 0;
}
void build(int l, int r, int rt) {
	ml[rt] = mr[rt] = sum[rt] = len[rt] = r - l + 1;
	tag[rt] = 0;
	if (l == r) return;
	int m = (l + r) >> 1;
	build(l, m, rt << 1);
	build(m + 1, r, rt << 1 | 1);
}
void update(int l, int r, int rt, int L, int R, int c) {
	pushdown(rt);
	if (L <= l && r <= R) {
		if (c == 1) sum[rt] = ml[rt] = mr[rt] = 0;
		else sum[rt] = ml[rt] = mr[rt] = len[rt];
		tag[rt] = c;
		return ;
	}
	int m = (l + r) >> 1;
	if (L <= m) update(l, m, rt << 1, L, R, c);
	if (R > m)  update(m + 1, r, rt << 1 | 1, L, R, c);
	pushup(rt);
}
int query(int l, int r, int rt, int x) {
	pushdown(rt);
	if (l == r) return l;
	int m = (l + r) >> 1;
	if (sum[rt << 1] >= x) return query(l, m, rt << 1, x);
	if (mr[rt << 1] + ml[rt << 1 | 1] >= x) return m - mr[rt << 1] + 1;
	else return query(m + 1, r, rt << 1 | 1, x);
}
int main() {
	scanf("%d %d", &n, &q);
	build(1, n, 1);
	while (q--) {
		int opt, x, y, p;
		scanf("%d", &opt);
		if (opt == 1) {
			scanf("%d", &x);
			if (sum[1] < x) {
				printf("0\n");
				continue;
			}
			p = query(1, n, 1, x);
			printf("%d\n", p);
			update(1, n, 1, p, p + x - 1, 1);
		} else {
			scanf("%d %d", &x, &y);
			update(1, n, 1, x, x + y - 1, 2);
		}
	}
	return 0;
}

