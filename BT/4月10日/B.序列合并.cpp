#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;


int n;
int a[100010];
int b[100010];
int x, y, z, k;
priority_queue<int, vector<int>, greater<int>> q;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		cin >> b[i];
	}
	sort(a + 1, a + n + 1);
	sort(b + 1, b + n + 1);
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (i * j > n) break;
			q.push(a[i] + b[j]);
		}
	}
	while (n--) {
		cout << q.top() << " ";
		q.pop();
	}
	return 0;
}
