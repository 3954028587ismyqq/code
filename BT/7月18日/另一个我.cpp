#include <iostream>
using namespace std;


int n;
int a[110];
int main() {
	cin >> n;
	int minn, maxn;
	minn = 0x3fffffff;
	maxn = -0x3fffffff;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		minn = min(minn, a[i]);
		maxn = max(maxn, a[i]);
	}
	if (maxn <= 0) {
		cout << abs(minn + (0 - maxn)) << endl;
		return 0;
	}
	if (minn >= 0) {
		cout << abs(maxn - minn) << endl;
		return 0;
	}
	cout << maxn + minn << endl;
}
