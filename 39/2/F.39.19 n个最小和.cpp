#include <algorithm>
#include <iostream>
#include <bitset>
#include <queue>
using namespace std;


int n;
int a[50010];
int b[50010];
struct p {
	int x, y;
	bool operator<(const p& o) const {
		return a[x] + b[y] > a[o.x] + b[o.y];
	}
};
bitset<50010> vis[50010];
//priority_queue<int, vector<int>, greater<int>> pq;
priority_queue<p> pq;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cin >> b[i];
	sort(a + 1, a + n + 1);
	sort(b + 1, b + n + 1);
	pq.push({1, 1});
	for (int i = 1; i <= n; i++) {
		int x, y;
		x = pq.top().x;
		y = pq.top().y;
		pq.pop();
		cout << a[x] + b[y] << " ";
		if (x < n && !vis[x + 1][y]) {
			pq.push({x + 1, y});
			vis[x + 1][y] = 1;
		}
		if (y < n && !vis[x][y + 1]) {
			pq.push({x, y + 1});
			vis[x][y + 1] = 1;
		}
	}
	return 0;
}
