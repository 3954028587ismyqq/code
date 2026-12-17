#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, t, ans;
vector<int> a;
int main() {
	cin >> n;
	ans = 0;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		a.push_back(t);
	}
	sort(a.rbegin(), a.rend());
	for (int i = 0; i < 32 && i < n; i++) {
		for (int j = 0; j < i; j++) {
			ans = max(ans, a[i] & a[j]);
		}
	}
	cout << ans << endl;
	return 0;
}
