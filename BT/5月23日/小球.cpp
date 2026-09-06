#include <iostream>
using namespace std;


int t, n, m, cnt;
int a[100005];
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		cnt = 0;
		for (int i = 1; i <= m; i++) {
			cin >> a[i];
			if (a[i] < n) {
				cnt += n - a[i];
			}
		}
		cout << max(0, n - cnt) << endl;
	}
	return 0;
}
