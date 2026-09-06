#include <iostream>
#include <cstring>
using namespace std;


int n, ans = 0x3fffffff;
int a[1010];
bool t[1010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = i; j <= n; j++) {
			bool f = 0;
			memset(t, 0, sizeof(t));
			for (int k = 1; k <= n; k++) {
				if (i <= k && k <= j) continue;
				if (t[a[k]]) f = 1;
				else t[a[k]] = 1;
			}
			if (!f) {
				ans = min(j - i + 1, ans);
			}
		}
	}
	cout << ans << endl;
	return 0;
}
