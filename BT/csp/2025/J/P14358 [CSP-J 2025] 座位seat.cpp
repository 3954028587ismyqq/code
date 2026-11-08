#include <iostream>
#include <algorithm>
using namespace std;


int n, m;
int a[110];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n * m; i++) cin >> a[i];
	a[0] = a[1];
	sort(a + 1, a + n * m + 1, greater<int>());
	int k = lower_bound(a + 1, a + 1 + n * m, a[0], greater<int>()) - a;
	int i = (k + n - 1) / n, c = (k % n ? k % n : n);
	if (!(i & 1))  c = n - c + 1;
	cout << i << ' ' << c;
	return 0;
}
