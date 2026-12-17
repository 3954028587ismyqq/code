#include <iostream>
#include <queue>
#include <vector>
using namespace std;


int w[1005];
int n, ans = 0;
priority_queue<int, vector<int>, greater<int>> pq;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
		pq.push(w[i]);
	}
	while (pq.size() > 1) {
		int t = pq.top();
		pq.pop();
		t += pq.top();
		pq.pop();
		pq.push(t);
		ans += t;
	}
	cout << ans << endl;
	return 0;
}
