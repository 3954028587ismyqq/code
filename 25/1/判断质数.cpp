#include <iostream>
using namespace std;


long long n;
bool cheak(long long n) {
	if (n == 1) return false;
	if (n == 2) return true;
	for (int i = 2; i * i <= n; i++) {
		if (n % i == 0) {
			return false;
		}
	}
	return true;
}
int main() {
	cin >> n;
	cout << (cheak(n) ? "Yes" : "No") << endl;
	return 0;
}
