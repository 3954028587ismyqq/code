#include <iostream>
#include <set>
using namespace std;


int n, k, t;
int l, r, mid;
multiset<int> a, b;
bool check(int x) {
	for (int i = 1; i <= k; i++) {
		
	}
}
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		a.insert(t);
	}
	r = r - l, l = 0;
	while (l < r) {
		b = a;
		mid = (l + r) >> 1;
		if (check(mid)) {
			l = mid;
		} else {
			r = mid - 1;
		}
	}
	cout << l << endl;
	return 0;
}
