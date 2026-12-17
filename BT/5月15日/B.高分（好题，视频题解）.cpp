#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int n, k;
int a[400010];
int x = 0x3fffffff;
priority_queue<int, vector<int>, greater<int> >pq;
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = k; i >= 1; i--) {
		if (pq.size() == 0 || a[i] < a[pq.top()]) {
			pq.push(i);
		}
	}
	for (int i = k + 1; i <= n; i++) {
		while (pq.size() >= 1 && a[pq.top()] < a[i]) {
			x = min(x, i - pq.top());
			pq.pop();
		}
	}
	if (x == 0x3fffffff) cout << "-1\n";
	else cout << x << '\n';
	return 0;
}

