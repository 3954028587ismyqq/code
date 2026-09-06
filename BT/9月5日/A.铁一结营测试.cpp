#include <iostream>
using namespace std;


int n, m, k, sum;
int main() {
	sum = 0;
	cin >> n >> m >> k;
	for (int i = 1; i <= n - 1; i++) {
		int t;
		cin >> t;
		sum += t;
	}
	if (n * k - sum > m) {
		cout << -1 << endl;
	} else {
		cout << max(0, n * k - sum) << endl;
	}
	return 0;
}
