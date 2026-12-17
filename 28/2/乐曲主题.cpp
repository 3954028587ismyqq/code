#include <iostream>
using namespace std;


int n, ans;
int a[5005], f[5005][5005];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n - 5; i++) {
		for (int j = i + 5; j <= n; j++) {
			if (a[i] - a[i - 1] == a[j] - a[j - 1]) {
				f[i][j] = min(i - j - 1, f[i - 1][j - 1] + 1);
				ans = max(ans, f[i][j]);
			}
		}
	}
	if (ans >= 4) {
		cout << ans + 1 << endl;
	} else {
		cout << 0 << endl;
	}
	return 0;
}
/*
30
25 27 30 34 39 45 52 60 69 79 69 60 52 45 39 34 30 26 22 18
82 78 74 70 66 67 64 60 65 80
*/
