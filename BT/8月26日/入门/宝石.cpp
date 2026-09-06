#include <iostream>
#include <algorithm>
using namespace std;


int n, t, k;
int l, r, sum, ans;
struct p {
	int i, w;
};
bool cmp(p a, p b) {
	return a.i < b.i;
}
p a[100010];
int main() {
	cin >> n >> t >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].i;
	}
	for (int i = 1; i <= n; i++) {
		cin >> a[i].w;
	}
	sort(a + 1, a + n + 1, cmp);
	l = 1;
	ans = sum = 0;
	for (int i = 1; i <= n; i++) {
		r = i;
		sum += a[r].w;
//		printf("add:\ti:%d j:%d \t%s\n", a[l].i, a[r].i - k + 1, (l <= r && a[l].i < a[r].i - k + 1 ? "true" : "false"));
		while (l <= r && a[l].i < a[r].i - k) {
			sum -= a[l].w;
			l++;
		}
		ans = max(ans, sum);
	}
	cout << ans << endl;
	return 0;
}
