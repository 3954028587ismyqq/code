#include <algorithm>
#include <iostream>
#include <stack>
using namespace std;


int n, m;
int op, l, r;
int d[100010];
int pl[100010];
int pr[100010];
int mx[2000010];
stack<int> w[2000010];
void update(int k) {
	while (!w[k].empty() && !d[w[k].top()]){
		w[k].pop();
	}
	if (w[k].empty()) mx[k] = 0;
	else mx[k] = w[k].top();
	mx[k] = max({mx[k], mx[k << 1], mx[k << 1 | 1]});
}
void insert(int k, int l, int r, int v) {
	if (pl[v] <= l && r <= pr[v]) {
		if (d[v]) w[k].push(v);
		update(k);
		return;
	}
	int mid = (l + r) >> 1;
	if (pl[v] <= mid) insert(k << 1, l, mid, v);
	if (pl[v] > mid) insert(k << 1 | 1, mid + 1, r, v);
	update(k);
}
int query(int k, int l, int r, int x, int y) {
	if (x <= l && r <= y) {
		return mx[k];
	}
	int mid = (l + r) >> 1, ret = 0;
	if (x <= mid) ret = max(ret, query(k << 1, l, mid, x, y));
	if (y > mid) ret = max(ret, query(k << 1 | 1, mid + 1, r, x, y));
	return ret;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> op >> pl[i] >> pr[i] >> d[i];
		if (op == 1) {
			insert(1, 1, n, i);
		} else if (op == 2) {
			while (d[i]) {
				int o = query(1, 1, n, pl[i], pr[i]);
				cout << o << " ";
				if (!o) break;
				int u = min(d[i], d[o]);
				d[i] -= i, d[o] -= u;
				if (!d[o]) insert(1, 1, n, o);
			}
			cout << endl;
		}
	}
	return 0;
}
