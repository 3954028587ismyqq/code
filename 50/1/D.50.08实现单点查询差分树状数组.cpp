#include <iostream>
using namespace std;
const int maxn = 110;
int a[maxn], C[maxn];
int n;
int lowbit(int x) {
	return x & (-x);
}
void update(int x, int v) {
	for (int i = x; i <= n; i += lowbit(i)) {
		C[i] += v;
	}
}
int getsum(int x) {
	int res = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		res += C[i];
	}
	return res;
}

int main() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		update(i, a[i] - a[i - 1]);
	}
	int q;
	cin >> q;
	while (q--) {
		int d, l, r, v;
		cin >> d;
		if (d == 0) {
			cin >> l;
			cout << getsum(l) << endl;
		} else {
			cin >> l >> r >> v;
			update(l, v);
			update(r + 1, -v);
			
		}
	}
	
	return 0;
}
