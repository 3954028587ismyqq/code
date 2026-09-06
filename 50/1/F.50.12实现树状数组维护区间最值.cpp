#include <iostream>
using namespace std;
#define print(fmt, ...) \
do { \
	printf("\033[31m"); \
	printf(fmt, ##__VA_ARGS__); \
	printf("\033[0m"); \
} while(0)



const int maxn = 110;
int n;
int a[maxn], C[maxn];
int lowbit(int x) {
	return x & (-x);
}
void init() {
	for (int i = 1; i <= n; ++i) {
		for (int j = i; j <= n; j += lowbit(j)) {
			C[j] = max(C[j], a[i]);
		}
	}
}
void update(int x, int v) {
	a[x] = v;
	for (int i = x; i <= n; i += lowbit(i)) {
		C[i] = a[i];
		for (int j = 1; j < lowbit(i); j *= 2) {
			C[i] = max(C[i], C[i - j]);
		}
	}
}
int getmax(int l, int r) {
	int ans = 0;
	while (r >= l) {
		ans = max(ans, a[r]);
		--r;
		for (; r - lowbit(r) >= l; r -= lowbit(r)) {
			ans = max(ans, C[r]);
		}
	}
	return ans;
}
int q;
int main() {
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	init();
	int q;
	cin >> q;
	while (q--) {
		int d, l, r;
		cin >> d >> l >> r;
		if (d == 0) {
			printf("%d\n", getmax(l, r));
		} else {
			update(l, r);
		}
	}
	return 0;
}
