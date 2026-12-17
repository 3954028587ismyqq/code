#include <iostream>
#include <vector>
using namespace std;


uint64_t n, sum;
vector<uint64_t> a;
uint64_t l, r, mid, ans, t;
bool check(const uint64_t& x) {
	sum = 0;
	for (int i = 1; i <= n + 1; i++) {
		if (a[i] > x) sum += x;
		else sum += a[i];
		if (sum >= x * n) return true;
	}
	return sum >= x * n;
}
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n + 1; i++) {
		scanf("%d", &t);
		a.push_back(t);
	}
	for (int v : a) r += v;
	l = 0, r /= n, ans = 0;
	while (l <= r) {
		mid = l + (r - l + 1) / 2;
		if (check(mid)) {
			ans = max(ans, mid);
			l = mid + 1;
		} else {
			r = mid - 1;
		}
	}
	printf("%d", ans);
	return 0;
}
