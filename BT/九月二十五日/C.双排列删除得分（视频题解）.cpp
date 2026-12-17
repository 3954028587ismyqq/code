#include <iostream>
#include <cmath>
using namespace std;


long long n, c;
int a[1010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		c += a[i] = max(a[i], a[i - 1] + 1);
	}
	cout << c;
	return 0;
}
