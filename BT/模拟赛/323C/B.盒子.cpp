#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;


struct node {
	int b, w;
};
bool cmp(node x, node y) {
	return x.b > y.b;
}
vector<int> mr;
node b[200010];
int n, m, a[200005];
priority_queue<int, vector<int>, greater<int>> c;
int check(int mid) {
	while (c.size()) c.pop();	
	mr.clear();
	int mrs = 0;
	for (int i = 1; i <= n; i++) {
		if (a[i] > mid) {
			mr.push_back(a[i] - mid);
			mrs++;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (a[i] < mid) {
			mr.push_back(a[i]);
		}
	}
	sort(mr.begin(), mr.end());
	if (mr.size() == 0) {
		return 0;
	}
	if (mr[mr.size() - 1] > mid) {
		return -1;
	}
	int r = 1, tot = 0;
	for (int i = mrs - 1; i >= 0; i--) {
		while (b[r].b >= mr[i]) {
			c.push(b[r].w);
			r++;
		}
		if (c.empty()) {
			return -1;
		}
		tot += c.top();
		c.pop();
	}
	return tot;
}
signed main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) cin >> b[i].b >> b[i].w;
	sort(b + 1, b + 1 + m, cmp);
	int l = 1, r = 1e9, mid;
	int ans = 1e9 + 1, sum = 0;
	while (l <= r) {
		mid = (l + r) / 2;
		int val = check(mid);
		if (val != -1) {
			r = mid - 1;
			ans = mid;
			sum = val;
		} else {
			l = mid + 1;
		}
	}
	cout << ans << " " << sum << endl;
	return 0;
}

