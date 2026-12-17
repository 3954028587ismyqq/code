#include <iostream>
using namespace std;


int n, sum;
int l, r, mid;
int a[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		l = 1, r = a[i];
		while (l < r) {
			mid = (l + r) >> 1;
			if (mid * (mid + 1) / 2 >= a[i]) {
				r = mid;
			} else {
				l = mid + 1;
			}
		}
		sum += l;
	}
	cout << sum << endl;
	return 0;
}
