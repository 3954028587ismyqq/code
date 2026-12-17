#include <iostream>
using namespace std;


long long n, m;
inline int f(long long n, long long m) {
//	cout << n << " " << m << endl;
	if (n <= 0 || m <= 0) return 0;
	return f(min(m - n, n), max(m - n, n)) + 1;
}
int main() {
	cin >> n >> m;
	cout << f(min(n, m), max(n, m)) << endl;
	return 0;
}
