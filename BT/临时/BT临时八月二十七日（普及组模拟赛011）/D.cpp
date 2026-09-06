#include <iostream>
#include <stdint.h>
using namespace std;


long long n, m, c[10];
long long z = INT64_MAX;
void dfs(long long k, long long last, long long a) {
	long long i;
	if (k == n + 1) {
		long long top = 0, x = c[0];
		long long b = 0;
		for (long long i = 1; i <= m; i++) {
			while (!x) x = c[++top];
			x--;
			b = b * 10 + top;
		}
		z = min(z, a * b);
		return;
	}
	for (long long i = last; i <= 9; i++) {
		if (c[i]) {
			c[i]--;
			dfs(k + 1, i, a * 10 + i);
			c[i]++;
		}
	}
}
int main() {
	cin >> n >> m;
	for (long long i = 0; i <= 9; i++) {
		cin >> c[i];
		c[i] = min(c[i], n + m);
	}
	if (n > m) swap(n, m);
	dfs(1, 0, 0);
	cout << z << endl;
	return 0;
}
