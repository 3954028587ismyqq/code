#include <iostream>
using namespace std;


int o(int m) {
	int res = m;
	for (int i = 2; i <= m / i; i++) {
		if (m % i == 0) {
			res = res / i * (i - 1);
			while (m % i == 0) m /= i;
		}
	}
	if (m > 1) res = res / m * (m - 1);
	return res;
}

int n, t;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> t;
//		printf("\033[31m");
		cout << o(t) << endl;
//		printf("\033[0m");
	}
	return 0;
}
