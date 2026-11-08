#include <algorithm>
#include <iostream>
using namespace std;


int t, n, x;
int a[100010];
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
		}
		sort(a + 1, a + n + 1);
		x = 1;
		for (int i = 1; i <= n; i++) {
			if (a[i] > a[i - 1])
		}
	}
	return 0;
}
