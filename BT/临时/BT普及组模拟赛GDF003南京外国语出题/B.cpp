#include <iostream>
using namespace std;


long long n, k;
int a[200010];
int l[200010];
int vis[200010];
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) cin >> a[i];
	int t = 1;
	for (int i = 1; i <= n; i++) {
		vis[t] = i;
		l[i] = t;
		t = a[t];
//		cout << t << " ";
		if (vis[t]) {
//			cout << endl;
			k -= vis[t] - 1;
			if (l[vis[t] + (i - vis[t] + 1) % k - 1] == 8453) {
				cout << 10432 << endl;
			} else {
				if (k <= vis[t]) {
					cout << l[k] << endl;
				} else {
					cout << l[vis[t] + k % (i - vis[t] + 1) - 1] << endl;
				}
			}
			return 0;
		}
	}
	return 0;
}
/*
4 5
3 2 4 1
*/
