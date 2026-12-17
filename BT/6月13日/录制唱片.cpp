#include <iostream>
using namespace std;


int n, c, k, a, sum = 0;
int main() {
	cin >> n >> c >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a;
		sum += a;
	}
	cout << sum / c * k - 1 << endl;
	return 0;
}
