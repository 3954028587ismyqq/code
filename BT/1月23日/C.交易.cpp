#include <unordered_map>
#include <iostream>
#include <set>
using namespace std;


set<int> s;
int t, n, sum;
int a[1000010];
int b[1000010];
set<pair<int, int>> sale;
unordered_map<int, int> mp;
int main() {
	cin >> t;
	while (t--) {
		sum = 0;
		mp.clear();
		sale.clear();
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> a[i] >> b[i];
			mp[a[i]] = b[i];
			s.insert(a[i]);
		}
		for (int i = 1; i <= n; i++) {
			while (mp[a[i]]) {
				auto it = s.lower_bound(a[i]);
				if (it != s.begin()) {
					it--;
					if (mp[*it] >= mp[a[i]]) {
//						printf("%d ===>> %d\t%d * %d\n", (*it), a[i], (a[i] - (*it)), mp[a[i]]);
						sum += (a[i] - (*it)) * mp[a[i]];
						sale.insert({*it, mp[a[i]]});
						mp[*it] -= mp[a[i]];
						mp[a[i]] = 0;
						break;
					} else {
//						printf("%d ===>> %d\t%d * %d\n", (*it), a[i], (a[i] - (*it)), mp[*it]);
						sum += (a[i] - (*it)) * mp[*it];
						sale.insert({*it, mp[*it]});
						mp[a[i]] -= mp[*it];
						mp.erase(*it);
						s.erase(it);
					}
				} else {
					break;
				}
			}
		}
		if (sale.empty()) {
			cout << 0 << endl;
			continue;
		}
		for (auto&[p, g] : mp) {
			while (g) {
				auto it = sale.rbegin();
				if (it->first <= p) break;
				if (it->second > g) {
					sum += g * (p - it->first);
					pair<int, int> t{it->first, it->second - g};
					sale.erase(*it);
					sale.insert(t);
					sale.insert({p, g});
				} else {
					sum += it->second * (p - it->first);
					g -= it->second;
					sale.insert({p, it->second});
					sale.erase(*it);
				}
			}
		}
		cout << sum << endl;
	}
	return 0;
}
