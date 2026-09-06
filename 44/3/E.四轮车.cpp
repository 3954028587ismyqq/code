#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <utility>
#include <functional>
using namespace std;

struct PairHash {
	std::size_t operator()(const std::pair<int, int>& p) const {
		return std::hash<int>{}(p.first) ^ (std::hash<int>{}(p.second) << 1);
	}
};


int n, x, y, cnt = 0;
unordered_set<pair<int, int>, PairHash> s;
unordered_map<int, unordered_map<int, bool>> mp;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> x >> y;
		mp[x][y] = 1;
		s.insert({x, y});
	}
	for (auto&[x, y] : s) {
		for (auto&[i, j] : s) {
			if (x == i || y == j) continue;
			if (x - i == y - j && mp[x][j] && mp[i][y]) {
				//				printf("\033[32m(%d, %d) (%d, %d)\n\033[0m", x, y, i, j);
				cnt++;
			}
		}
	}
	cout << (cnt >> 1) << endl;
	return 0;
}
