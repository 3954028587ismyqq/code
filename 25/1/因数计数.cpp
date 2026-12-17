#include <iostream>
using namespace std;


long long n;
long long count(long long n) {
	long long cnt = 0;
	for (int i = 1; i * i <= n; i++) {
		if (n % i == 0) {
			cnt += 2;
		}
		if (i * i == n) {
			cnt--;
		}
	}
	return cnt;
}
int main() {
	cin >> n;
	cout << count(n) << endl;
	return 0;
}
