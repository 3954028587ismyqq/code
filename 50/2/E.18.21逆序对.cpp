#include <algorithm>
#include <iostream>
using namespace std;


int64_t n, ans;
int64_t a[500010];
int64_t c[500010];
int64_t id[500010];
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
void update(int64_t x) {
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
	}
	sort(id + 1, id + n + 1, [](int64_t i, int64_t j) {
		if (a[i] != a[j]) return a[i] > a[j];
		return i > j;
		});
	
	for (int64_t i = 1; i <= n; i++) {
		ans += getsum(id[i]);
		update(id[i]);
	}
	cout << ans << endl;
	return 0;
}
