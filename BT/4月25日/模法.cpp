#include <iostream>
#include <stdio.h>
#include <cmath>
using namespace std;


string a;
long long mod, sum, ans;
int main() {
	cin >> mod;
	getchar();
	getline(cin, a);
	while (a.size() >= 10) {
		sum = 0;
		for (int i = 0; i < 10; i++) {
			sum = sum * 10 + (a[i] - '0');
		}
		ans += (sum % mod) * (long(pow(10, a.size() - 10)) % mod);
		ans %= mod;
		a = a.substr(10);
	}
	if (a.size()) {
		sum = 0;
		for (int i = 0; i <= a.size(); i++) {
			sum = sum * 10 + (a[i] - '0');
		}
		ans += (sum % mod) * (long(pow(10, a.size() - 10)) % mod) % mod;
		ans %= mod; 
	}
	cout << ans << endl;
	return 0;
}
