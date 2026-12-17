#include <unordered_set>
#include <unordered_map>
#include <iostream>
using namespace std;
using ull = unsigned long long;


ull ans;
ull t, n;
ull a[200010];
ull fa[200010];
ull cnt[200010];
unordered_set<ull> list;
unordered_map<ull, ull> ancestor;
ull find(const ull& x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
bool add(ull x, ull y) {
	if (x == 0 || y == 0) {
		return false;
	}
	x = find(x);
	y = find(y);
	if (x != y) {
		fa[x] = y;
		ans--;
		return true;
	}
	return false;
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		ans = n - 1;
		for (ull i = 1; i <= n; i++) {
			fa[i] = i;
			cin >> a[i];
			if (ancestor[a[i]] == 0) {
				ancestor[a[i]] = i;
				list.insert(a[i]);
			} else {
				bool f = add(ancestor[a[i]], i);
				if (f) cnt[a[i]]++;
			}
		}
		for (const ull& it : list) {
			add(ancestor[it], ancestor[it - 1]);
			add(ancestor[it], ancestor[it + 1]);
			if (ancestor[it - 1] | ancestor[it + 1] == 0) {
				ans += cnt[it];
			}
		}
		list.clear();
		ancestor.clear();
		cout << ans << endl;
	}
	return 0;
}
