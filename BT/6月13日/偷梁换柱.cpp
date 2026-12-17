#include <bits/stdc++.h>
using namespace std;


long long n, m, l, r, cnt = 0;
long long a[5010], vis[5010];
int main() {
	cin >> n >> m;
	for (long long i = 1; i <= m; i++) {
		cin >> l >> r;
		for (long long j = l; j <= r; j++) {
			a[j] = i;
		}
	}
	for (long long i = 1; i <= n; i++) {
		if (a[i] && !vis[a[i]]) {
			cnt++;
			vis[a[i]] = true;
		}
	}
	cout << cnt << endl;
	return 0;
}
