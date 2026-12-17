#include <algorithm>
#include <iostream>
using namespace std;


int n, t, cnt = 0;
pair<int, int> a[25010];
int main() {
	cin >> n >> t;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].first >> a[i].second;
	}
	sort(a + 1, a + n + 1);
	int l = 0, r = 0;
	for (int i = 1; i <= n; i++) {
		if (a[i].first > r) {
			if (a[i].first > r + 1) {
				cout << -1;
				return 0;
			}
			l = a[i].first;
			r = a[i].second;
			cnt++;
		}
		if (a[i].second > r) {
			if (a[i].first > l) {
				l = a[i].first;
				cnt++;
			}
			r = a[i].second;
		}
	}
	if (r < t) {
		cout << -1;
		return 0;
	}
	cout << cnt;
	return 0;
}
