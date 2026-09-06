#include <iostream>
using namespace std;


int l, r;
int x, y, k;
int n, m, op;
uint64_t a[200010];
uint64_t c[200010];
int lowbit(int x) {
	return x&(-x);
}
uint64_t getsum(int x) {
	int sum = 0;
	while (x) {
		sum += c[x];
		x -= lowbit(x);
	}
	return sum;
}
void update(int x, int v) {
	while (x <= n) {
		c[x] += v;
		x += lowbit(x);
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		update(i, a[i]);
	}
	while (m--) {
		cin >> op;
		if (op == 1) {
			cin >> x >> y >> k;
			for (int i = 0; i <= min(y, x - 1); i++) {
				for (int j = 0; j * x + i <= n; j++) {
					update(j * x + i + 1, k);
				}
			}
		} else {
			cin >> l >> r;
			cout << getsum(r) - getsum(l - 1) << endl;
		}
	}
	return 0;
}
