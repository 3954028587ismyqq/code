#include <unordered_set>
#include <iostream>
using namespace std;

namespace std {
	template <>
	struct hash<std::pair<int, int>> {
		std::size_t operator()(const std::pair<int, int>& p) const {
			return std::hash<int>{}(p.first) ^ (std::hash<int>{}(p.second) << 1);
		}
	};
}


int n, k, a;
int mod2[220];
int mod5[220];
unordered_set<pair<int, int>> x, y;
int main() {
	cin >> n >> k;
	x.insert({0, 0});
	for (int i = 1; i <= n; i++) {
		cin >> a;
		while (a % 2 == 0) {
			mod2[i]++;
			a /= 2;
		}
		while (a % 5 == 0) {
			mod5[i]++;
			a /= 5;
		}
		
	}
	return 0;
}
