#include <iostream>
#include <algorithm>
using namespace std;


int n, m;
int a[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	cin >> m;
	sort(a + 1, a + n + 1);
	int mp = upper_bound(a + 1, a + n + 1, m) - a - 1;
	cout << abs((mp - (mp == m)) - (n - mp)) + (mp != m) << endl;
	return 0;
}
