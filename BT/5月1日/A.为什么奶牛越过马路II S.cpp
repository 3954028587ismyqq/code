#include <iostream>
using namespace std;


int n, k, b;
int a[100010];
int sum[100010];
int main() {
	scanf("%d %d %d", &n, &k, &b);
	for (int i = 1; i <= b; i++) {
		scanf("%d", a + i);
		sum[a[i]]++;
	}
	for (int i = 1; i <= n; i++) {
		sum[i] += sum[i - 1];
	}
	int ans = 0x3fffffff;
	for (int i = 1; i <= n; i++) {
		if (i + k > n) break;
		ans = min(ans, sum[i + k - 1] - sum[i - 1]);
	}
	printf("%d", ans);
	return 0;
}
