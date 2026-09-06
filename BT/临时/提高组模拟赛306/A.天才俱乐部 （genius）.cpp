#include <iostream>
using namespace std;


int sum;
bool ans;
int a[110];
int t, n, s;
bool check(int k) {
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		ans += a[i] % k;
	}
	return ans == s;
}
int main() {
	cin >> t;
	while (t --> 0) {
		cin >> n >> s;
		sum = 0, ans = 0;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			sum += a[i];
		}
		sum -= s;
		if (sum < 0) {
			cout << "NO\n";
			continue;
		}
		if (sum == 0) {
			cout << "YES\n";
			continue;
		}
		for (int i = 2; i <= sum / i; i++) {
			if (sum % i == 0) {
				ans = check(i) || check(sum / i);
				if (ans) break;
			}
		}
		if (ans) cout << "YES\n";
		else cout << "NO\n";
	}
	return 0;
}
