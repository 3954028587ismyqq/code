#include <iostream>
using namespace std;


int n, a, b, m, x, y, d, t;
int exgcd(int a, int b, int& x, int& y) {
	if (b == 0) {
		x = 1, y = 0;
		return a;
	}
	int x1, y1, gcd;
	gcd = exgcd(b, a % b, x1, y1);
	x = y1, y = x1 - a / b * y1;
	return gcd;
}
int main() {
	scanf("%d", &n);
	while (n--) {
		scanf("%d %d %d", &a, &b, &m);
		d = exgcd(a, m, x, y);
		if (b % d == 0) {
			t = m / d;
			printf("%d\n", (x * (b / d) % t + t) % t);
		} else {
			printf("impossible\n");
		}
	}
	return 0;
}
