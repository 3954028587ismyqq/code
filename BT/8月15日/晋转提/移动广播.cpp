#include <iostream>
#include <cstring>
#include <cmath>
using namespace std;


long long n, cnt, ans;
long long a[25010];
long long b[25010];
long long c[25010];
bool vis[25010];
bool mp[25010];
int main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i] >> b[i] >> c[i];
	}
	ans = 0;
	for (long long i = 1; i <= n; i++) {
		bool f = true;
		memset(vis, 0, sizeof(vis));
		memset(mp, 0, sizeof(mp));
		cnt = 1;
		vis[i] = 1;
		while (f) {
			f = false;
			for (long long j = 1; j <= n; j++) {
				if (!vis[j] || mp[j]) continue;
				mp[j] = 1;
				for (long long i = 1; i <= n; i++) {
					if (vis[i]) continue;
					if (c[j] >= sqrt(abs(a[i] - a[j]) * abs(a[i] - a[j]) + abs(b[i] - b[j]) * abs(b[i] - b[j]))) {
						vis[i] = 1;
						cnt++;
						f = true;
//						cout << i << " ";
					}
				}
			}
		}
//		cout << "\t" << cnt << endl;
		ans = max(ans, cnt);
	}
	cout << ans << endl;
	return 0;
}
