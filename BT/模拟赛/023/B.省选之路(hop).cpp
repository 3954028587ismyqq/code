#include <algorithm>
#include <iostream>
using namespace std;


int n, m, ans;
int p[2000010];
int f[2000010];
pair<int, int> a[100010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		auto&[u, w] = a[i];
		cin >> w >> u;
	}
	m = 0;
	sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; i++) {
		auto[u, w] = a[i];
		m += min(u - a[i - 1].first, 18);
		p[m] += w;
	}
	fill_n(f + 1, m, -1);
	for (int i = 0; i <= m; i++) {
		if (i >= 4 && f[i - 4] != -1) f[i] = max(f[i], f[i - 4] + p[i]);
		if (i >= 7 && f[i - 7] != -1) f[i] = max(f[i], f[i - 7] + p[i]);
		ans = max(ans, f[i]);
	}
	cout << ans << endl;
	return 0;
}
