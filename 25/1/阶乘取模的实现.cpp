#include <iostream>
using namespace std;


const int mod = 1000000007;
int fac[1000005];
int main() {
	int n;
	cin >> n;
	long long sum = 1;
	for (int i = 1; i <= n; i++) {
		sum = (i % mod * sum % mod) % mod;
	}
	cout << sum << endl;
	return 0;
}
