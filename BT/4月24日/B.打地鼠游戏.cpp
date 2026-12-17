#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;


int a[100010];
int b[100010];
int n, maxn, ans;
priority_queue<int> v;
struct cmp{
	bool operator()(const int& i, const int& j) const {
		return a[i] < a[j];
	}
};
priority_queue<int, vector<int>, cmp> pq;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cin >> b[i];
	for (int i = 1; i <= n; i++) pq.push(i);
	maxn = *max_element(a + 1, a + n + 1);
	for (int i = maxn; i >= 1; i--) {
		if (pq.empty()) break;
		if (v.empty()) i = a[pq.top()];
		while (pq.size() && a[pq.top()] == i) {
			v.push(b[pq.top()]);
			pq.pop();
		}
		ans += v.top();
		v.pop();
	}
	cout << ans << endl;
	return 0;
}
