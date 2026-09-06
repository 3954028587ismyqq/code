#include <bits/stdc++.h>
using namespace std;


int n, j;
int sieve[100005];
int main() {
	cin >> n;
	for (int i = 2; i <= n + 1; i++) {
		if (!sieve[i]) {
			for (j = 2 * i; j <= n + 1; j += i) {
				sieve[j] = 1;
			}
		}
	}
	if (n > 2) {
		cout << "2\n";
	} else {
		cout << "1\n";
	}
	for (int i = 2; i <= n + 1; i++) {
		if (!sieve[i]) {
			cout << "1 ";
		} else {
			cout << "2 ";
		}
	}
	return 0;
}
