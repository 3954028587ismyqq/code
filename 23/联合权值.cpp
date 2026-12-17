#include <stdio.h>
#include <vector>
#include <iostream>
using namespace std;


long long n;
long long w[200005];
vector<long long> g[200005];
long long ans, ans2, sumi;
long long max1, max2;
long long v, u;

int main() {
	scanf("%d", &n);
	for (long long i = 1; i <= n - 1; i++) {
		scanf("%d %d", &v, &u);
		g[v].push_back(u);
		g[u].push_back(v);
	}
	for (long long i = 1; i <= n; i++) {
		scanf("%d", &w[i]);
	}
	for (long long i = 1; i <= n; i++) {
		max1 = -1, max2 = -1;
		for (long long& it : g[i]) {
			if (w[it] > max1) {
				max2 = max1;
				max1 = w[it];
			} else if (w[it] > max2) {
				max2 = w[it];
			}
		}
		ans = max(ans, max1 * max2);
	}
	for (long long i = 1; i <= n; i++) {
//		printf("\t\tans2=%d\n", ans2);
		sumi = 0;
		for (long long& it : g[i]) {
			sumi += w[it];
		}
		for (long long& it : g[i]) {
			ans2 += w[it] * (sumi - w[it]) % 10007;
//			printf("\tans2=%d\n", ans2);
		}
	}
//	printf("ans2=%d\n", ans2);
	cout << ans << " " << ans2 % 10007 << endl;
	return 0;
}
/*
5
1 2
2 3
3 4
4 5
1 5 2 3 10

 */
