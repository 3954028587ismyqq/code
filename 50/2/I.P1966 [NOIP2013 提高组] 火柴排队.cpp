#include <algorithm>
#include <iostream>
using namespace std;

const int mod = 99999997;


int n;
uint64_t ans;
int a[100010];
int b[100010];
int l[100010];
int c[100010];
int ida[100010];
int idb[100010];
int lowbit(int x) {
	return x&(-x);
}
void update(int x, int y) {
	while (x <= n) {
		c[x] += y;
		x += lowbit(x);
	}
}
int query(int x) {
	uint64_t ans = 0;
	while (x) {
		ans += c[x];
		x -= lowbit(x);
	}
	return ans;
}
bool cmp1(int i, int j) {
	return ida[i] < ida[j];
}
bool cmp2(int i, int j) {
	return idb[i] < idb[j];
}
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; ++i) {
		scanf("%d", &ida[i]);
		a[i] = i;
	}
	for (int i = 1; i <= n; ++i) {
		scanf("%d", &idb[i]);
		b[i] = i;
	}
	sort(a + 1, a + 1 + n, cmp1);
	sort(b + 1, b + 1 + n, cmp2);
	for (int i = 1; i <= n; ++i) {
		l[a[i]] = b[i];
	}
	for (int i = n; i >= 1; i--) {
		ans = (ans + query(l[i] - 1)) % mod;
		update(l[i], 1);
	}
	printf("%lld", ans);
	return 0;
}

