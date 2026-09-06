#include <unordered_map>
#include <iostream>
using namespace std;


int a[1010];
int n, l, r, ans, sum;
unordered_map<int, int> t;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		t[a[i]]++;
		if (t[a[i]] == 2) sum++;
	}
	ans = 0x3fffffff;
	for (int r = 1; r <= n; r++) {
		t[a[r]]--;
		if (t[a[r]] == 1) {
			sum--;
		}
		while (!t[a[l]] && l < r) {
			t[a[l]]++;
			l++;
		}
		if (sum == 0) {
			ans = min(ans, r - l + 1);
		}
	}
	cout << ans << endl;
	return 0;
}
