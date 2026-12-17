#include <algorithm>
#include <iostream>
using namespace std;


int n, ans;
int a[100010];
int b[100010];
bool check(int now) {
	if (now == 1) return 1;
	for (int i = 0; i < now; i++) b[i] = a[i];
	sort(b + 1, b + now);
	int limit = n - now;
	for (int i = 1; i < now; i++) {
		if (b[i] > limit) return 0;
		limit++;
	}
	return 1;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	int le = 0, r = n;
	while (le <= r) {
		int mid = (le + r) >> 1;
		if (check(mid)) {
			ans = mid;
			le = mid + 1;
		} else r = mid - 1;
	}
	printf("%d\n", n - ans);
	return 0;
}

