#include <algorithm>
#include <iostream>
using namespace std;


int sum;
int t, n, m;
int a[100010];
bool check() {
	for (int i = 1; i < n; i++) {
		if (a[i] > a[i + 1]) {
			return false;
		}
	}
	return true;
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		sum = 0;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			sum += a[i];
		}
		if (!check()) {
			sort(a + 1, a + n + 1);
			if (a[1] + a[2] > m) 
				sum -= a[1] + a[2] - m;
		}
		cout << sum << endl;
	}
	return 0;
}
