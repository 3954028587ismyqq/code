#include <unordered_set>
#include <iostream>
using namespace std;


int n, m, l, r;
int a[1000010];
namespace tree {
	bool c[4000010];
	unordered_set<int> t[4000010];
	void build(const int& id, const int& l, const int& r) {
		if (l == r) {
			c[id] = 0;
			t[id].insert(a[l]);
			return;
		}
		int mid = (l + r) >> 1;
		build(id << 1, l, mid);
		build(id << 1 | 1, mid + 1, r);
		if (c[id << 1] || c[id << 1]) {
			c[id] = 1;
		} else {
			t[id].insert(t[id << 1].begin(), t[id << 1].end());
			t[id].insert(t[id << 1 | 1].begin(), t[id << 1 | 1].end());
			if (t[id].size() < t[id << 1].size() + t[id << 1 | 1].size()) {
				c[id] = 1;
			}
		}
	}
	tuple<bool, unordered_set<int>> query(const int& x, const int& y, const int& id, const int& l, const int& r) {
//		cout << l << " " << r << endl;
		if (x <= l && r <= y) {
			return {c[id], t[id]};
		}
		int mid = (l + r) >> 1;
		bool r1 = 0, r2 = 0;
		unordered_set<int> s1, s2;
		if (x <= mid) tie(r1, s1) = query(x, y, id << 1, l, mid);
		if (r1 || y > mid) tie(r2, s2) = query(x, y, id << 1 | 1, mid + 1, r);
		if (r1 || r2) {
			return {1, {}};
		}
		mid = s1.size() + s2.size();
		s1.insert(s2.begin(), s2.end());
		if ((int)s1.size() < mid) {
			return {1, {}};
		}
		return {0, s1};
	}
}
inline char Sc() {
	static const int LEN = 1 << 25;
	static char Buf[LEN], *OP = Buf, *ED = Buf;
	return (OP == ED) ? (ED = (OP = Buf) + fread(Buf, 1, LEN, stdin), *OP++) : (*OP++);
}
inline void Rd(int &x) {
	char c;
	for (x = 0, c = Sc(); c < 48; c = Sc());
	for (; c > 47; c = Sc())x = (x << 1) + (x << 3) + (c ^ 48);
}
int main() {
//	freopen("B.in", "r", stdin);
//	freopen("B.out", "w", stdout);
	Rd(n), Rd(m);
	for (int i = 1; i <= n; i++) Rd(a[i]);
	tree::build(1, 1, n);
	for (int i = 1; i <= m; i++) {
		Rd(l), Rd(r);
		const auto&[ret, _] = tree::query(l, r, 1, 1, n);
		putchar('0' + (!ret));
		putchar('\n');
	}
	return 0;
}
