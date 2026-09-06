#include <iostream>
#include <numeric>
using namespace std;


int n, res;
int a[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		if (res == 0) res = a[i];
		else res = gcd(res, a[i]);
	}
	cout << res << endl;
	return 0;
}
