#include <iostream>
#include <queue>
using namespace std;


int64_t n, w, ans;
int64_t r[1000010];
int64_t dp[1000010];
priority_queue<pair<int64_t, int64_t>> pq;
namespace tree {
	int64_t a[4000010];
	void update(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y) {
		if (l == r) {
			a[id] = y;
			return;
		}
		int64_t mid = (l + r) >> 1;
		if (x <= mid) update(id << 1, l, mid, x, y);
		else update(id << 1 | 1, mid + 1, r, x, y);
		a[id] = max(a[id << 1], a[id << 1 | 1]);
	}
	int64_t query(int64_t id, int64_t l, int64_t r, int64_t x, int64_t y) {
		if (y < x) return 0;
//		cout << l << " " << r << endl;
		if (x <= l && r <= y) {
			return a[id];
		}
		int64_t mid = (l + r) >> 1, res = 0;
		if (y > mid) res = query(id << 1 | 1, mid + 1, r, x, y);
		if (x <= mid) res = max(res, query(id << 1, l, mid, x, y));
		return res;
	}
}
int main() {
	cin >> n;
	for (int64_t i = 1; i <= n; i++) cin >> r[i];
	for (int64_t i = 1; i <= n; i++) {
		cin >> w;
		pq.push({-(i + r[i]), i});
		while (pq.size() && -pq.top().first <= i) {
			tree::update(1, 1, n, pq.top().second, dp[pq.top().second]);
			pq.pop();
		}
//		cout << 1;
		dp[i] = tree::query(1, 1, n, 1, i - r[i]) + r[i] * w;
		ans = max(ans, dp[i]);
//		cout << dp[i] << " ";
	}
//	cout << endl;
	cout << ans << endl;
	return 0;
}
