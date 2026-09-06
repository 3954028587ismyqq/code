#include <algorithm>
#include <iostream>
#include <cmath>
using namespace std;
#define abs(x) max((x), -(x))


int64_t ans, n, a, b, x, y, s;
int64_t exgcd(int64_t a, int64_t b) { // 扩展欧几里得算法
	if (b == 0) {
		x = 1, y = 0;
		return a;
	}
	int64_t d = exgcd(b, a % b);
	int64_t tmp = x;
	x = y, y = tmp - a / b * y;
	return d;
}
int main() {
	scanf("%lld %lld %lld", &n, &a, &b);
	if (a > b) swap(a, b);
	int64_t d = exgcd(a, b); // 计算d = gcd(a, b)和ax+by=d
	int64_t xx = b / d;
	while (n--) {
		scanf("%lld", &s);
		s = abs(s); // 防止负数
		if (s % d != 0) { // gcd(a,b)如何加减都无法消除
			puts("-1");
			return 0;
		}
		int64_t p = x, q = y;
		p *= (s / d); // 用特解计算通解
		p = (p % xx + xx) % xx;
		q = (s - a * p) / b; // 通解
		// t=0时和t=-1时的解的最小值
		ans += min(abs(p) + abs(q), abs(p - xx) + abs(q + a * xx / b));
	}
	printf("%lld", ans);
}
