#include <algorithm>
#include <iostream>
using namespace std;


int n, m, mid, x;
pair<int, int> a[50010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].first >> a[i].second;
	}
	sort(a + 1, a + n + 1, [](auto x, auto y) {
		if (x.second != y.second) return x.second > y.second;
		return x.first < y.first;
	});
	mid = a[m * 3 / 2].second;
	for (int i = 1; i <= n; i++) {
		if (a[i].second >= mid) {
			x++;
		}
	}
	cout << mid << " " << x << endl;
	for (int i = 1; i <= n; i++) {
		if (a[i].second >= mid) {
			cout << a[i].first << " " << a[i].second << endl;
		}
	}
	return 0;
}
