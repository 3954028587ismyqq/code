#include <iostream>
using namespace std;


long long n, ans = 1e9;
long long a1, a2;
long long b1, b2;
long long c1, c2;
long long sum(long long n, long long m, long long v) {
	if (n % m == 0) {
		return n / m * v;
	} else {
		return (n / m + 1) * v;
	}
}
int main() {
	cin >> n;
	cin >> a1 >> a2 >> b1 >> b2 >> c1 >> c2;
	ans = min(sum(n, a1, a2), ans);
	ans = min(sum(n, b1, b2), ans);
	ans = min(sum(n, c1, c2), ans);
	cout << ans << endl;
	return 0;
}
