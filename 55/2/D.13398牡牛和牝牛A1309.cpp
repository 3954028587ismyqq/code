#include <iostream>
using namespace std;

const int mod = 5000011;


int n, k;
int f[100010];
int main() {
	cin >> n >> k;
	for (int i = 1; i <= k + 1; i++) {
		f[i] = i + 1;
	}
	for (int i = k + 2; i <= n; i++) {
		f[i] = (f[i - 1] + f[i - k - 1]) % mod;
	}
	cout << f[n] << endl;
	return 0;
}
