#include <iostream>
using namespace std;
const int maxn = 110;
int a[maxn];
int n;
int C[2][maxn];
int lowbit(int x) {
	return x & (-x);
}
void update(int x, int v, int fg) {
	for (int i = x; i <= n; i += lowbit(i)) {
		C[fg][i] += v;
	}
}
int getsum(int x, int fg) {
	int res = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		res += C[fg][i];
	}
	return res;
}
int getans(int x) {
	return (x + 1) * getsum(x, 0) - getsum(x, 1);
}

int main() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		update(i, a[i] - a[i - 1], 0);
		update(i, i * (a[i] - a[i - 1]), 1);
	}
	int q;
	cin >> q;
	while (q--) {
		int d, l, r, v;
		cin >> d;
		if (d == 0) {
			cin >> l >> r;
			cout << getans(r) - getans(l - 1) << endl;
		} else {
			cin >> l >> r >> v;
			update(l, v, 0);
			update(r + 1, -v, 0);
			update(l, v * l, 1);
			update(r + 1, -v * (r + 1), 1);
			
		}
	}
	return 0;
}
