#include <iostream>
using namespace std;


const int n = 31622;

int l, r, ans;
int v[1000010];
int ct[1000010];
bool vis[n + 10];
int main() {
	cin >> l >> r;
	for (int i = l; i <= r; i++) v[i - l] = i;
	vis[0] = vis[1] = true;
	for (int i = 2; i <= n; i++) {
		if (!vis[i]) {
			for (int j = (l + i - 1) / i * i; j <= r; j += i) {
				int x = v[j - l];
				while (x % i == 0) {
					ct[j - l]++;
					x /= i;
				}
				v[j - l] = x;
			}
		}
		for (int j = i + i; j <= n; j += i) vis[j] = true;
	}
	for (int i = l; i <= r; i++) {
		if (v[i - l] > 1) ct[i - l]++;
		ans += !vis[ct[i - l]];
	}
	cout << ans << endl;
	return 0;
}
