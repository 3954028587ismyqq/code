#include <iostream>
using namespace std;


int n, k, c, w;
int t[100010];
int v[100010];
float dp[100010];
int main() {
	scanf("%d %d %d %d", &n, &k, &c, &w);
	for (int i = 1; i <= n; i++) {
		scanf("%d %d", &t[i], &v[i]);
	}
	for (int i = n; i >= 1; i--) {
		if (t[i] == 1) {
			dp[i] = max(dp[i + 1], dp[i + 1] * (1 - 0.01f * k) + v[i]);
		} else {
			dp[i] = max(dp[i + 1], dp[i + 1] * (1 + 0.01f * c) - v[i]);
		}
	}
	printf("%.2lf\n", dp[1] * w);
	return 0;
}
