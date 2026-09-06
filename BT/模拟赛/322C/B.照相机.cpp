#include <iostream>
#include <queue>
using namespace std;


int64_t n, ans;
int64_t a[500010];
priority_queue<int64_t> q;
int main() {
	cin >> n;
	for (int64_t i = 1; i <= n; i++) {
		cin >> a[i];
		a[i] += a[i - 1];
	}
	for (int64_t i = 1; i <= n - 1; i++) {
		q.push(-a[i]);
		if (q.top() + a[i] > 0) {
			ans += q.top() + a[i];
			q.pop();
			q.push(-a[i]);
		}
	}
	cout << ans + a[n] << endl;
	return 0;
}
