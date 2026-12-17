#include <iostream>
#include <algorithm>
#include <unordered_map>
using namespace std;


int ans;
int t, n, m;
int a[30000010];
int func(int start) {
	int p, cnt;
	int maxn, minn;
	p = start, cnt = 0;
	maxn = -1, minn = 0x3fffffff;
	do{
		maxn = max(maxn, a[p]);
		minn = min(minn, a[p]);
		if (maxn - minn > m) {
			cnt++;
			maxn = minn = a[p];
		}
		p = (p + 1) % n;
	} while(p != start);
	return cnt + 1;
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 0; i < n; i++) {
			cin >> a[i];
		}
		ans = func(min_element(a, a + n) - a);
		cout << ans << endl;
	}
	return 0;
}
