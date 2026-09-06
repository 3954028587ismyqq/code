#include <iostream>
using namespace std;


int n, q, v, c[110];
int lowbit(int x) {
	return x & (-x);
}
int getsum(int x) {
	int sum = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		sum += c[i];
	}
	return sum;
}
void update(int x, int v) {
	for (int i = x; i <= n; i += lowbit(i)) {
		c[i] += v;
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> v;
		update(i, v);
	}
	cin >> q;
	while (q--) {
		int l, r;
		cin >> l >> r;
		cout << getsum(r) - getsum(l - 1) << endl;
	}
	return 0;
}
