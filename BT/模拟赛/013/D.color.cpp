#include <iostream>
#include <cstdint>
using namespace std;

int sum;
int n, a, cnt;
int cnt2, cnt3;
__int128 ans;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a;
		cnt += a;
		if (a >= 2) cnt2++, sum += (n - 1);
		if (a >= 3) cnt3++, sum += (n - 2);
	}
	ans = 1;
	for (int i = 1; i <= cnt; i++) {
		int x = i;
		while (x % 2 == 0 && cnt2) {
			x /= 2;
			cnt2--;
		}
		while (x % 3 == 0 && cnt3) {
			x /= 3;
			cnt3--;
		}
		ans *= x;
	}
	cout << ans - sum << endl;
	return 0;
}
