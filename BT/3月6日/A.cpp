#include <algorithm>
#include <iostream>
using namespace std;


int n, x;
pair<int, uint64_t> a[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		auto&[x, y] = a[i];
		cin >> x >> y;
	}
	cin >> x;
	sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; i++) {
		a[i].second += a[i - 1].second;
	}
	int pl, pr;
	uint64_t ans;
	pl = pr = 1, ans = 0;
	while (pr <= n) {
		while (pr <= n && a[pr].first - a[pl].first <= x) {
			pr++;
		}
		ans = max(ans, a[pr - 1].second - a[pl - 1].second);
		while (pl < n && a[pl].first == a[pl + 1].first) {
			pl++;
		}
		pl++;
	}
	cout << ans << endl;
	return 0;
}
