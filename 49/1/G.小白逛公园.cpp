#include<cstdio>
#include<algorithm>
using namespace std;
#define N 500001
struct Node {
	int maxv, maxl, maxr, sumv;
} T[N << 2];
inline void pushup(Node &rt, const Node &ls, const Node &rs) {
	if (ls.maxr < 0 && rs.maxl < 0)
		rt.maxv = max(ls.maxr, rs.maxl);
	else {
		rt.maxv = 0;
		if (ls.maxr > 0)
			rt.maxv += ls.maxr;
		if (rs.maxl > 0)
			rt.maxv += rs.maxl;
	}
	rt.maxv = max(rt.maxv, ls.maxv);
	rt.maxv = max(rt.maxv, rs.maxv);
	rt.maxl = max(ls.maxl, ls.sumv + rs.maxl);
	rt.maxr = max(rs.maxr, rs.sumv + ls.maxr);
	rt.sumv = ls.sumv + rs.sumv;
}
void buildtree(int rt, int l, int r) {
	if (l == r) {
		scanf("%d", &T[rt].maxv);
		T[rt].sumv = T[rt].maxl = T[rt].maxr = T[rt].maxv;
		return;
	}
	int m = (l + r >> 1);
	buildtree(rt << 1, l, m);
	buildtree(rt << 1 | 1, m + 1, r);
	pushup(T[rt], T[rt << 1], T[rt << 1 | 1]);
}
void update(int p, int v, int rt, int l, int r) {
	if (l == r) {
		T[rt].sumv = T[rt].maxl = T[rt].maxr = T[rt].maxv = v;
		return;
	}
	int m = (l + r >> 1);
	if (p <= m) update(p, v, rt << 1, l, m);
	else update(p, v, rt << 1 | 1, m + 1, r);
	pushup(T[rt], T[rt << 1], T[rt << 1 | 1]);
}
Node query(int ql, int qr, int rt, int l, int r) {
	if (ql <= l && r <= qr) return T[rt];
	int m = (l + r >> 1);
	if (ql <= m && m < qr) {
		Node res;
		pushup(res, query(ql, qr, rt << 1, l, m), query(ql, qr, rt << 1 | 1, m + 1, r));
		return res;
	} else if (ql <= m) return query(ql, qr, rt << 1, l, m);
	else return query(ql, qr, rt << 1 | 1, m + 1, r);
}
int n, m;
int main() {
	int op, x, y;
	scanf("%d%d", &n, &m);
	buildtree(1, 1, n);
	for (; m; --m) {
		scanf("%d%d%d", &op, &x, &y);
		if (op == 1) {
			if (x > y)
				swap(x, y);
			printf("%d\n", query(x, y, 1, 1, n).maxv);
		} else update(x, y, 1, 1, n);
	}
	return 0;
}

