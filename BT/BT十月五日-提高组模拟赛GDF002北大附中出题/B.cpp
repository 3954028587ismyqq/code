/*
#include <iostream>
using namespace std;


long long n;
long long ans = INT64_MAX;
int main() {
cin >> n;
for (long long i = 1; i <= n / i; i++) {
if (n % i == 0) {
ans = min(ans, i + n / i);
}
}
cout << ans - 2 << endl;
return 0;
}
*/
#include <iostream>
using namespace std;


long long n;
long long x, y;
long long ans = INT64_MAX;
int main() {
	cin >> n;
	x = 1, y = n;
	while (x <= y) {
		if (x * y == n) ans = min(ans, x + y);
		if (x * y >= n) {
			y--;
		} else {
			x++;
		}
	}
	cout << ans - 2 << endl;
	return 0;
}
