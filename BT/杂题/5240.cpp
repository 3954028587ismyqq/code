#include <iostream>
using namespace std;


int n, x, ans;
int a[30010];
int main() {
	cin >> n;
	x = 0;
	ans = n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		if (a[i] == 1) x++;
	}
	for (int i = 1; i <= n; i++) {
		if (a[i] == 2) x++;
		else x--;
		ans = min(x, ans);
	}
	cout << ans << endl;
	return 0;
}
