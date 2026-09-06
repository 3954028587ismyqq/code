#include <iostream>
#include <deque>
using namespace std;


int n, k, ans;
int a[10000010], b[10000010];
deque<int> qi, qx;
int main() {
	cin >> n >> k;
	ans = 0x3fffffff;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		cin >> b[i];
	}
	int l = 1, r = 0;
	while (r < n) {
		++r;
		while ((!qi.empty()) && a[r] <= a[qi.back()]) qi.pop_back();
		while ((!qx.empty()) && b[r] >= b[qx.back()]) qx.pop_back();
		qi.push_back(r);
		qx.push_back(r);
		
		while (l <= r && b[qx.front()] - a[qi.front()] >= k) {
			if (r - l + 1 < ans) {
//				printf("\n");
//				printf("l: %d\tr: %d\n", l, r);
//				printf("qx: a[%d]: %d\tqi: b[%d]: %d\n", qx.front(), b[qx.front()], qi.front(), a[qi.front()]);
//				printf("%d - %d + 1 = %d\n", r, l, r - l + 1);
			}
			ans = min(ans, r - l + 1);
			l++;
			while ((!qi.empty()) && qi.front() < l) qi.pop_front();
			while ((!qx.empty()) && qx.front() < l) qx.pop_front();
		}
	}
	if (ans == 0x3fffffff) {
		cout << "So Sad!" << endl;
	} else {
		cout << ans << endl;
	}
	return 0;
}
