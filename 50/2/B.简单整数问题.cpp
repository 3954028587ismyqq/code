#include <iostream>
using namespace std;


int64_t n, m;
int64_t a[100010];
int64_t c[100010];
int64_t lowbit(int64_t x) {
	return x&(-x);
}
void update(int64_t x, int64_t v) {
	while (x <= n) {
		c[x] += v;
		x += lowbit(x);
	}
}
int64_t query(int64_t x) {
	int64_t result = 0;
	while (x) {
		result += c[x];
		x -= lowbit(x);
	}
	return result;
}
int main() {
	cin >> n >> m;
	for (int64_t i = 1; i <= n; i++) {
		cin >> a[i];
		update(i, a[i] - a[i - 1]);
	}
	while (m--) {
		char op;
		cin >> op;
		if (op == 'C') {
			int64_t l, r, d;
			cin >> l >> r >> d;
			update(l, d);
			update(r + 1, -d);
		} else {
			int64_t x;
			cin >> x;
			cout << query(x) << endl;
		}
	}
	return 0;
}
