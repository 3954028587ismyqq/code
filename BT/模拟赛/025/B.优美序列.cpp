#include <bits/stdc++.h>
using namespace std;


int n;
int c[100010];
deque<int> q[100010];
void add(const int& x, const int& y) {
	for (int i = x; i <= n; i += i & (-i)) {
		c[i] += y;
	}
}
int query(const int& x) {
	int ans = 0;
	for (int i = x; i > 0; i -= i & (-i)) {
		ans += c[i];
	}
	return ans;
}

int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; ++i) {
		int x;
		scanf("%d", &x);
		q[x].push_back(i);
		add(i, 1);
	}
	long long ans = 0;
	for (int i = 1; i <= 100000; ++i) {
		while (q[i].size()) {
			int x = q[i].front(), a = query(x - 1);
			int y = q[i].back(), b = query(n) - query(y);
			if (a < b) {
				ans += a;
				add(x, -1);
				q[i].pop_front();
			} else {
				ans += b;
				add(y, -1);
				q[i].pop_back();
			}
		}
	}
	printf("%lld\n", ans);
	return 0;
}
