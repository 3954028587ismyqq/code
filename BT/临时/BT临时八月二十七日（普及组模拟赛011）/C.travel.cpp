#include <iostream>
#include <cstring>
using namespace std;


long long n, m, t;
long long v =  0x3fffffff, sum;
int main() {
	cin >> n >> m;
	for (long long i = 1; i <= n; i++) {
		cin >> t;
		sum += t;
		v = min(t, v);
	}
	cout << sum + (m - 1) * v << endl;
	return 0;
}
