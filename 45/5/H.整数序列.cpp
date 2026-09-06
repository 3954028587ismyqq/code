#include <algorithm>
#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;


int exgcd(int a, int b, int &x, int &y) {
	int d = a;
	if (b != 0) {
		d = exgcd(b, a % b, y, x);
		y -= (a / b) * x;
	} else {
		x = 1;
		y = 0;
	}
	return d;
}
int a[110];
int x[110];
int y[110];
int ans[110];
int n, p, b, g;
int main() {
	scanf("%d%d%d", &n, &p, &b);
	for (int i = 1; i <= n; i++) {
		scanf("%d", &a[i]);
		a[i] %= p;
	}
	a[n + 1] = p;
	g = a[1];
	for (int i = 1; i <= n; i++)
		g = exgcd(g, a[i + 1], x[i], y[i]);
	if (b % g) {
		printf("NO\n");
		return 0;
	}
	printf("YES\n");
	g = b / g, y[0] = 1;
	for (int i = n; i >= 1; i--) {
		g = (g * x[i] % p + p) % p;
		ans[i] = (g * y[i - 1] % p + p) % p;
	}
	for (int i = 1; i <= n; i++) {
		printf("%d ", ans[i]);
	}
	return 0;
}

