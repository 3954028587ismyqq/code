#include <iostream>
using namespace std;


int t, s, p, sum;
unsigned long long x;
unsigned long long cnt;
int main() {
	scanf("%d", &t);
	while (t--) {
		scanf("%llu %d", &x, &s);
		p = 1, cnt = 0, sum = 0;
		auto t = x;
		while (t) {
			sum += t % 10;
			t /= 10;
		}
		for (; sum > s;) {
			while(x % 10 == 0) {
				x /= 10;
				p *= 10;
			}
			if (sum - (x % 10) + 1)
			cnt += (10 - (x % 10)) * p;
			x += 
			p *= 10;
		}
	}
	return 0;
}
