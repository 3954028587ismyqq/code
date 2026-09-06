#include<iostream>
#include<algorithm>
using namespace std;


int f[1400000], n, m, w[110], val[110];
int main() {
	cin >> m >> n;
	for (int i = 1; i <= m; i++)cin >> w[i];
	for (int i = 1; i <= m; i++)cin >> val[i];
	for (int i = 1; i <= m; i++) {
		for (int j = 0; j < 1400000; j++) {
			if (j >= w[i])f[j] = max(f[j], f[j - w[i]] + val[i]);
		}
	}
	int ans = 0;
	while (n--) {
		int wt;
		cin >> wt;
		ans += lower_bound(f, f + 1400000, wt) - f;
	}
	cout << ans << endl;
	return 0;
}

