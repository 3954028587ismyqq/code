#include <algorithm>
#include <iostream>
using namespace std;


int a[100010];
long long sum;
int main() { // O(n ^ 2 log n)
int n, m, x, k;
	cin >> n >> m >> x >> k;
	for (int i = 1; i <= n; i++) cin >> a[i];
	sort(a + 1, a + n + 1);
	for (int i = k; i <= k + x - 1; i++) sum += a[i];
	cout << sum << endl;
	sum = 0;
	for (int i = 1; i <= m; i++) {
		cin >> a[n + i];
		sort(a + 1, a + n + i + 1);
		sum = 0;
		for (int i = k; i <= k + x - 1; i++) sum += a[i];
		cout << sum << endl;
	}
	return 0;
}
