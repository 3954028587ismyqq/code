#include <algorithm>
#include <iostream>
using namespace std;


int n, ans = 0;
int a[105], to[105], cnt[105];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + n + 1);
	a[0] = -0x3fffffff;
	a[n + 1] = 0x3fffffff;
	for (int i = 1; i <= n; i++) {
		if (a[i] - a[i - 1] > a[i + 1] - a[i]) {
			to[i] = i + 1;
			cnt[i + 1]++;
		} else {
			to[i] = i - 1;
			cnt[i - 1]++;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (!cnt[i]) {
			ans++;
		}
	}
	for (int i = 1; i <= n; i++) {
		if (cnt[i] == 1 && cnt[i + 1] == 1 && to[i] == i + 1 && to[i + 1] == i) {
			ans++;
		}
	}
	cout << ans << endl;
	return 0;
}
