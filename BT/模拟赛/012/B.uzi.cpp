#include <iostream>
using namespace std;


int n, cnta, cntb;
int a[100010];
int b[100010];
int main() {
//	freopen("test.in", "r", stdin);
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		b[i] = a[i];
	}
	for (int i = 2; i <= n; i++) {
		if (i % 2) {
			if (a[i] >= a[i - 1]) {
				a[i] = INT32_MIN;
				cnta++;
			}
			if (b[i] <= b[i - 1]) {
				b[i] = INT32_MAX;
				cntb++;
			}
		} else {
			if (a[i] <= a[i - 1]) {
				a[i] = INT32_MAX;
				cnta++;
			}
			if (b[i] >= b[i - 1]) {
				b[i] = INT32_MIN;
				cntb++;
			}
		}
	}
	cout << min(cnta, cntb) << endl;
	return 0;
}
