#include <iostream>
#include <queue>
using namespace std;
using ll = long long;
const int N = 100005;
int n, a[N][4];
priority_queue<int> pq[4];
void solve() {
	cin >> n;
	for (int i = 1; i <= 3; i++)
		while (pq[i].size())
			pq[i].pop();
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		int mx = 0, mx2 = 0; // 最喜欢、次喜欢
		for (int j = 1; j <= 3; j++) {
			cin >> a[i][j];
			if (!mx || a[i][j] > a[i][mx]) {
				mx2 = mx;
				mx = j;
			} else if (!mx2 || a[i][j] > a[i][mx2])
				mx2 = j;
		}
		ans += a[i][mx];
		pq[mx].push(a[i][mx2] - a[i][mx]);
	}
	for (int i = 1; i <= 3; i++)
		while (pq[i].size() > (n >> 1)) {
			ans += pq[i].top();
			pq[i].pop();
		}
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int T;
	for (cin >> T; T--; solve());
	return 0;
}

