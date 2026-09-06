#include <iostream>
using namespace std;


int n, m, t;
int fa[100010];
int cnt[100010];
uint64_t ans, sum;
int main() {
	scanf("%d %d", &n, &m);
	for (int i = 2; i <= n; i++) {
		scanf("%d", &fa[i]);
		cnt[fa[i]]++;
	}
	for (int i = 1; i <= m; i++) {
		scanf("%d", &t);
		ans += cnt[t] + 1 + (t != 1);
//		cout << cnt[t] + 1 + (t != 1) << endl;
	}
	printf("%lld", ans);
	return 0;
}
/*
6 3
1 1 2 3 3
1 2 3
*/
