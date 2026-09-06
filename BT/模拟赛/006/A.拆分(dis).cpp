#include <iostream>
using namespace std;


uint64_t t[1010];
uint64_t n, a, num;
long long ans = 0;
int main() {
	scanf("%lld", &n);
	for (uint64_t i = 1; i <= n; i++) {
		scanf("%lld", &a);
		t[a]++;
	}
	num = t[0];
	for (uint64_t i = 1; i <= 1000; i++) {
		if (t[i] < num) {
			ans += (num - t[i]) * i;
			num = t[i];
		}
		if (num == 0) break;
	}
	printf("%lld", ans);
	return 0;
}
