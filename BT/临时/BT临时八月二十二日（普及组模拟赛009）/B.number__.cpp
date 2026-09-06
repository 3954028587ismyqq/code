#include <iostream>
using namespace std;


int t, n, m, sum;
int main() {
	cin >> t;
	while (t--) {
		sum = 0;
		cin >> n >> m;
		for (int i = m; i <= n; i+=m) {
			sum += i % 10;
		}
		cout << sum << endl;
	}
	return 0;
}
