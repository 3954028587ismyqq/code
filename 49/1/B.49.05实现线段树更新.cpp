#include <iostream>
using namespace std;

const int maxn = 110;

int a[maxn];
int minv[maxn << 2];
inline void pushup(const int& id) {
	minv[id] = min(minv[id << 1], minv[id << 1 | 1]);
}
void build(int l, int r, int id = 1) {
	if (l == r) {
		minv[id] = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(l, mid, id << 1);
	build(mid + 1, r, id << 1 | 1);
}
void update(int l, int r, int i, int v, int id = 1) {
	if (l == r) {
		minv[id] = v;
		return;
	}
	int mid = (l + r) >> 1;
	if (i <= mid) update(l, mid, i, v, id << 1);
	else update(mid + 1, r, i, v, id << 1 | 1);
	pushup(id);
}
int n;
int main() {
	string a;
	cin >> a;
	cout << a;
	return 0;
	//////////////
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	build(1, n);
	return 0;
}

