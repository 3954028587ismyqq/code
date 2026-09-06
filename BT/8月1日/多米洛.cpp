#include <unordered_map>
#include <iostream>
using namespace std;


int n, t;
int f, j;
int ans;
namespace std {
	template<>
	struct hash<pair<int, int>> {
		size_t operator()(const pair<int, int>& p) const {
			return ((size_t)p.first << 31) | p.second;
		}
	};
}
unordered_map<pair<int, int>, bool> mp;
int main() {
	cin >> n >> t;
	ans = (n - 2) * (n - 2);
	for (int i = 1; i <= t; i++) {
		cin >> f >> j;
		for (int i = 2; i < n; i++) {
			int x, y;
			if (f == 1) {
				x = i;
				y = j;
			} else {
				x = j;
				y = i;
			}
			bool is = (f == 1 ? mp[{x, y}] : mp[{x, y}]);
			if (is) {
				break;
			}
			mp[{x, y}] = true;
			ans--;
		}
	}
	cout << ans << endl;
	return 0;
}
