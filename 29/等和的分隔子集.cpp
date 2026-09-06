#include <iostream>
using namespace std;


long long n, v;
long long f[400] = {0};
int main() {
	cin >> n;
	v = n * (n + 1) / 2;
	if (v % 2) {
		cout << 0 << endl;
		return 0;
	}
	v /= 2;
	f[0] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = v; j >= i; j--) {
			f[j] += f[j - i];
		}
	}
	cout << f[v] / 2 << endl;
	return 0;
}
