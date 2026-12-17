#include <set>
#include <iostream>
#include <algorithm>
using namespace std;


int n, t, ans;
int b[1000010];
multiset<int> a;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> t, a.insert(t);
	for (int i = 1; i <= n; i++) cin >> b[i];
	sort(b + 1, b + n + 1);
	for (int i = 1; i <= n; i++) {
		auto t = a.lower_bound(b[i]);
		if (t == a.end()) n--, ans--;
		else {
			if (*t > b[i]) ans++;
			a.erase(t);
		}
	}
	cout << ans << endl;
	return 0;
}
