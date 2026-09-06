#include <iostream>
using namespace std;


int n, t;
int dpa[200010], dpb[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		dpa[t] = max(dpa[t], dpa[t - 1] + 1);
	}
	for (int i = 1; i <= n; i++) {
		cin >> t;
		dpb[t] = max(dpb[t], dpb[t - 1] + 1);
	}
	int maxn = 0;
	for (int i = 1; i <= n; i++) {
		maxn = max(maxn, min(dpa[i], dpb[i]));
	}
	cout << maxn << endl;
	return 0;
}
