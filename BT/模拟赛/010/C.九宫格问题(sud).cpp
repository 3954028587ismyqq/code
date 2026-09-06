#include <algorithm>
#include <iostream>
using namespace std;


int t;
uint64_t a[5][5];
uint64_t ans, minn;
int main() {
	cin >> t;
	while (t--) {
		ans = 0;
		for (int i = 1; i <= 3; i++) {
			for (int j = 1; j <= 3; j++) {
				cin >> a[i][j];
				ans += a[i][j] / 3;
				a[i][j] = a[i][j] % 3;
			}
		}
		for (int i = 1; i <= 3; i++) {
			minn = min({a[i][1], a[i][2], a[i][3]});
			ans += minn;
			a[i][1] -= minn;
			a[i][2] -= minn;
			a[i][3] -= minn;
			minn = min({a[1][i], a[2][i], a[3][i]});
			ans += minn;
			a[1][i] -= minn;
			a[2][i] -= minn;
			a[3][i] -= minn;
		}
		cout << ans << endl;
	}
	return 0;
}
