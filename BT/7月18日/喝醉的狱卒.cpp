#include <iostream>
using namespace std;


int t, n, top = 1;
int cnt[100010];
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		if (n > top) {
			for (int i = top + 1; i <= n; i++) {
				for (int j = 1; j * i <= 100000; j++) {
					cnt[j * i]++;
				}
			}
			top = n;
		}
		int ans = n & 1; // 第一个为n%2
		for (int i = 2; i <= n; i++) {
			if (!(cnt[i] & 1)) ans++;
		}
		cout << ans << endl;
	}
	return 0;
}
