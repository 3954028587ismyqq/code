#include <unordered_map>
#include <iostream>
#include <set>
using namespace std;


set<int> s;
int t, n, maxn;
unordered_map<int, int> mp;
int main() {
	cin >> t;
	for (int i = 1; i <= t; i++) {
		cin >> n;
		maxn = 0;
		s.clear();
		mp.clear();
		for (int i = 1; i <= n; i++) {
			int a, t;
			cin >> a;
			t = 10000 - abs(100 - a) * abs(100 - a);
			mp[t]++;
			if (mp[t] > maxn) {
				s.clear();
				s.insert(t);
				maxn = mp[t];
			} else if (mp[t] == maxn) {
				s.insert(t);
			}
		}
		printf("Case #%d:\n", i);
		if (s.size() == mp.size() && n != 1) {
			printf("Bad Mushroom\n");
		} else {
			for (int i : s) {
				printf("%d ", i);
			}
			printf("\n");
		}
	}
	return 0;
}
