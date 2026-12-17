#include <algorithm>
#include <iostream>
using namespace std;


long long n;
bool cheak(int n) {
	for (int i = 2; i * i <= n; i++) {
		if (n % i == 0) {
			return false;
		}
	}
	return true;
}
int main() {
	cin >> n;
	for (int i = 2; i <= n - 1; i++) {
		if (n % i == 0 && cheak(i)) {
			cout << n/i << endl;
			return 0;
		}
	}
	return 0;
}
