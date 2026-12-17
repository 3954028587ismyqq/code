#include <algorithm>
#include <iostream>
using namespace std;


int n, ans;
int a[1010][1010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= i; j++) {
			cin >> a[i][j];
			a[i][j] += max(a[i - 1][j - 1], a[i - 1][j]);
			ans = max(ans, a[n][j]);
		}
	}
	cout << ans << endl;
	return 0;
}
