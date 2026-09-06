#include <iostream>
#include <queue>
using namespace std;


int n;
int a[50010], b;
//priority_queue<int, vector<int>, greater<int>> pq;
priority_queue<int> pq;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) {
		cin >> b;
		for (int j = 1; j <= n; j++) {
			pq.push(b + a[j]);
			if ((int)pq.size() > n) pq.pop();
		}
	}

	for (int i = 1; i <= n; i++) {
		a[i] = pq.top();
		pq.pop();
	}
	for (int i = 1; i <= n; i++) {
		cout << a[n - i + 1] << " ";
	}
	return 0;
}
