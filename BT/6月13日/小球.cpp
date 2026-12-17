#include <iostream>
#include <cstring>
using namespace std;


int n, maxn, sum, ans = 0;
int a[200010];
bool vis[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int m = 1; m <= n - 1; m++) {
		memset(vis, false, sizeof(vis));
		sum = 0;
		for (int j = m; j <= n; j++) {
			maxn = 1;
			for (int k = 1; k <= j; k++) {
				if ((!vis[k]) && a[maxn] < a[k]) {
					maxn = k;
				}
			}
			sum += a[maxn];
			vis[maxn] = true;
		}
		cout << sum << endl;
	}
	return 0;
}
/*
5
114	1	1	4	5
114	115	116	120	125


*/
