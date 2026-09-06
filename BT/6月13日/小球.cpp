#include <algorithm>
#include <iostream>
using namespace std;


long long n, ans = 0;
long long a[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		ans += a[i];
	}
	sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; i++) {
		cout << ans << " ";
		ans -= a[i];
	}
	return 0;
}
