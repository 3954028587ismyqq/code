#include <iostream>
using namespace std;


long long n, s;
long long minn, c, y, ans = 0;
int main() {
	cin >> n >> s;
	for (long long i = 1; i <= n; i++) {
		cin >> c >> y;
		if (i == 1) {
			minn = c;
		} else {
			minn = min(c, minn + s);
		}
		ans += minn * y;
	}
	cout << ans << endl;
	return 0;
}
/*

*/
