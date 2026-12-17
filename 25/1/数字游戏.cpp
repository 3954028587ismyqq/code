#include <algorithm>
#include <iostream>
using namespace std;


long long n, m, mod;
char op;
long long k;
int main() {
	cin >> n >> m >> mod;
	while (m--) {
		cin >> op >> k;
		switch (op) {
			case '+':
				n = (n + (k % mod)) % mod;
				break;
			case '-':
				n = (n - (k % mod) + mod) % mod;
				break;
			case '*':
				n = (n * (k % mod)) % mod;
				break;
		}
	}
	cout << n << endl;
	return 0;
}
