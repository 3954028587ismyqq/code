#include <iostream>
#include <queue>
using namespace std;


int64_t n, m;
int64_t x, k;
uint64_t ans;
int64_t a[100010];
priority_queue<int64_t> lq; // 1 ~ k - 1
priority_queue<int64_t> rq; // k ~ k + x - 1
int main() {
//	freopen("test.in", "r", stdin);
//	freopen("test.out", "w", stdout);
	scanf("%lld %lld %lld %lld", &n, &m, &x, &k);
	for (int64_t i = 1; i <= n; i++) {
		scanf("%lld", &a[i]);
		lq.push(a[i]);
		if (lq.size() == (size_t)k) {
			rq.push(lq.top());
			ans += lq.top();
			lq.pop();
		}
		if (rq.size() > (size_t)x) {
			ans -= rq.top();
			rq.pop();
		}
	}
	printf("%lld\n", ans);
	for (int64_t i = 1; i <= m; i++) {
		scanf("%lld", &a[i]);
		lq.push(a[i]);
		rq.push(lq.top());
		ans += lq.top();
		lq.pop();
		ans -= rq.top();
		rq.pop();
		printf("%lld\n", ans);
	}
	return 0;
}
