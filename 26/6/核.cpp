#include <iostream>
using namespace std;


int n, m;
long long f[55];
int main() {
	cin >> n >> m;
	f[0] = 1;
	for (int i = 1; i <= n; i++) {
		if (i < m) {
			f[i] = 2 * f[i - 1];
		} else if (i == m) {
			f[i] = 2 * f[i - 1] - 1;
		} else {
			f[i] = 2 * f[i - 1] - f[i - m - 1];
		}
	}
	cout << f[n] << endl;
	return 0;
}
