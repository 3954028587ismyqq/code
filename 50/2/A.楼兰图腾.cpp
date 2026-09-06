#include <iostream>
#include <cstring>
using namespace std;


int64_t n;
int64_t a[200010];
int64_t c[200010];
int64_t le[200010];
uint64_t gr[200010];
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
	int64_t ret = 0;
	while (x) {
		ret += c[x];
		x -= lowbit(x);
	}
	return ret;
}
int main() {
	cin >> n;
	for (int64_t i = 1; i <= n; i++) {
		cin >> a[i];
		le[i] = query(a[i] - 1);
		gr[i] = query(n) - query(a[i]);
		update(a[i], 1);
	}
	memset(c, 0, sizeof(c));
	int64_t res1 = 0, res2 = 0;
	for (int64_t i = n; i >= 1; i--) {
		res1 += le[i] * query(a[i] - 1);
		res2 += gr[i] * (query(n) - query(a[i]));
		update(a[i], 1);
	}
	cout << res2 << " " << res1 << endl;
	return 0;
}
