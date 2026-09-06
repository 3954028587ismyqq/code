#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


int64_t n, m, ans;
int64_t a[1000010];
int64_t c[1000010];
int64_t id[1000010];
int64_t lbig[1000010];
int64_t lowbit(int64_t x) {
	return x & (-x);
}
int64_t getsum(int64_t x) {
	int64_t sum = 0;
	while (x) {
		sum += c[x];
		x -= lowbit(x);
	}
	return sum;
}
void update(int64_t x, int n) {
	while (x <= n) {
		c[x]++;
		x += lowbit(x);
	}
}
int main() {
	cin >> n;
	for (int64_t i = 1; i <= n; i++) {
		cin >> a[i];
		id[i] = i;
		m = max(m, a[i]);
	}
	sort(id + 1, id + n + 1, [](int64_t i, int64_t j) {
		return a[i] > a[j];
	});
	for (int64_t i = 1; i <= n; i++) {
		lbig[id[i]] = getsum(id[i]);
		update(id[i], n);
//		printf("lbig[%lld]=%lld\n", id[i], lbig[id[i]]);
	}
//	printf("\n");
	memset(c, 0, sizeof(c));
//	sort(id + 1, id + n + 1, [](int64_t i, int64_t j) {
//		return a[i] < a[j];
//	});
	for (int64_t i = n; i >= 1; i--) {
		ans += lbig[i] * getsum(a[i]);
//		printf("rsmall[%lld]=%lld\ta[i]=%lld\n", i, getsum(a[i]), a[i]);
		update(a[i], m);
	}
//	printf("\n");
	cout << ans << endl;
	return 0;
}
