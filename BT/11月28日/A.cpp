#include <iostream>
#include <algorithm>
using namespace std;


int n;
int a[100010];
long long ans;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		ans += a[i];
	}
	sort(a + 1, a + n + 1, greater<int>());
	for (int i = 3; i <= n; i += 3) {
		ans -= a[i];
	}
	cout << ans << endl;
	return 0;
}
