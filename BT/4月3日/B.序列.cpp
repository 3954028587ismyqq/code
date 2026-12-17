#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

class SegTree {
	vector<int> mn;
	int n;
public:
	SegTree(int size) {
		n = size;
		mn.assign(4 * n, INF);
	}
	
	void update(int idx, int val, int node = 1, int l = 0, int r = -1) {
		if (r == -1) r = n - 1;
		if (l == r) {
			mn[node] = min(mn[node], val);
			return;
		}
		int mid = (l + r) / 2;
		if (idx <= mid) update(idx, val, node * 2, l, mid);
		else update(idx, val, node * 2 + 1, mid + 1, r);
		mn[node] = min(mn[node * 2], mn[node * 2 + 1]);
	}
	
	int query(int ql, int qr, int node = 1, int l = 0, int r = -1) {
		if (r == -1) r = n - 1;
		if (ql > qr) return INF;
		if (ql <= l && r <= qr) return mn[node];
		int mid = (l + r) / 2;
		int res = INF;
		if (ql <= mid) res = min(res, query(ql, qr, node * 2, l, mid));
		if (qr > mid) res = min(res, query(ql, qr, node * 2 + 1, mid + 1, r));
		return res;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	int n;
	cin >> n;
	vector<int> a(n);
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}
	
	int m = n / 2;
	vector<pair<int, int>> pairs(m);
	vector<int> all_vals;
	
	for (int i = 0; i < m; i++) {
		int left = a[i];
		int right = a[n - i - 1];
		pairs[i] = {left, right};
		all_vals.push_back(left);
		all_vals.push_back(right);
	}
	
	// 离散化
	sort(all_vals.begin(), all_vals.end());
	all_vals.erase(unique(all_vals.begin(), all_vals.end()), all_vals.end());
	int V = all_vals.size();
	
	auto get_id = [&](int val) {
		return lower_bound(all_vals.begin(), all_vals.end(), val) - all_vals.begin();
	};
	
	vector<int> dp(V, INF);
	
	// 初始化第一对
	auto [l, r] = pairs[0];
	int lid = get_id(l), rid = get_id(r);
	if (l == r) {
		dp[lid] = 0;
	} else {
		dp[lid] = 1;
		dp[rid] = 1;
	}
	
	// 线段树维护前缀最小值
	SegTree seg(V);
	for (int i = 0; i < V; i++) {
		if (dp[i] < INF) {
			seg.update(i, dp[i]);
		}
	}
	
	for (int i = 1; i < m; i++) {
		auto [left, right] = pairs[i];
		int lid = get_id(left), rid = get_id(right);
		
		vector<int> new_dp(V, INF);
		
		// 尝试选 left
		if (lid > 0) {
			int min_prev = seg.query(0, lid - 1);
			if (min_prev < INF) {
				int cost = (left == right) ? 0 : 1;
				new_dp[lid] = min(new_dp[lid], min_prev + cost);
			}
		}
		
		// 尝试选 right
		if (rid > 0) {
			int min_prev = seg.query(0, rid - 1);
			if (min_prev < INF) {
				int cost = (left == right) ? 0 : 1;
				new_dp[rid] = min(new_dp[rid], min_prev + cost);
			}
		}
		
		// 整体最小值用于新值情况
		int global_min = seg.query(0, V - 1);
		if (global_min < INF) {
			for (int j = 0; j < V; j++) {
				new_dp[j] = min(new_dp[j], global_min + 2);
			}
		}
		
		// 更新 dp 和线段树
		dp = new_dp;
		seg = SegTree(V);  // 重建线段树
		for (int j = 0; j < V; j++) {
			if (dp[j] < INF) {
				seg.update(j, dp[j]);
			}
		}
	}
	
	int ans = INF;
	for (int i = 0; i < V; i++) {
		ans = min(ans, dp[i]);
	}
	
	cout << ans << "\n";
	
	return 0;
}
