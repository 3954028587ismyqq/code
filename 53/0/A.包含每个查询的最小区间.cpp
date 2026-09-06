#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;


struct p {
	int len;
	int end;
	bool operator<(const p& other) const {
		return this->len > other.len;
	}
};
int n, m;
int tot = 1;
int q[100010];
int id[100010];
int ans[100010];
priority_queue<p> pq;
pair<int, int> a[100010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		int l, r;
		cin >> l >> r;
		a[i].first = l;
		a[i].second = r;
	}
	for (int i = 1; i <= m; i++) {
		cin >> q[i];
		id[i] = i;
	}
	sort(a + 1, a + n + 1);
	sort(id + 1, id + m + 1, [&](const int& i, const int& j) {
		return q[i] < q[j];
	}); 
	for (int i = 1; i <= m; i++) {
		while (tot <= n && a[tot].first <= q[id[i]]) {
			pq.push({a[tot].second - a[tot].first + 1, a[tot].second});
			tot++;
		}
		while (pq.size() && pq.top().end < q[id[i]]) pq.pop();
		if (pq.empty()) ans[id[i]] = -1;
		else ans[id[i]] = pq.top().len;
	}
	for (int i = 1; i <= m; i++) {
		cout << ans[i] << " ";
	}
	return 0;
}
