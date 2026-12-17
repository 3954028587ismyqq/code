#include <iostream>
#include <vector>
#include <stack>
#include <tuple>
using namespace std;


int64_t m;
int64_t M, D;
int64_t a[1000005];
vector<int64_t> g[1000005];
int main() {
	a[0] = 0x3ffffff;
	cin >> m;
	bool z = true;
	for (int64_t i = 1; i <= m; i++) {
		cin >> a[i];
		if (a[i] == 1) z = false;
	}
	if (z) {
		cout << "0\n";
		return 0;
	}
	for (int64_t i = 1; i < m; i++) {
		int64_t x, y;
		cin >> x >> y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	stack<tuple<int64_t, int64_t, int64_t>> s;
	s.push({1, 0, 0});
	while (!s.empty()) {
		auto [c, p, d] = s.top();
		s.pop();
		if (a[c] != a[p]) d++;
		if (a[c] == 1 && d > D) {
			D = d;
			M = c;
		}
		for (int64_t n : g[c]) {
			if (n != p) {
				s.push({n, c, d});
			}
		}
	}
	D = 0;
	s.push({M, 0, 0});
	while (!s.empty()) {
		auto [c, p, d] = s.top();
		s.pop();
		if (a[c] != a[p]) d++;
		if (a[c] == 1 && d > D) {
			D = d;
			M = c;
		}
		for (int64_t n : g[c]) {
			if (n != p) {
				s.push({n, c, d});
			}
		}
	}
	cout << (D + 1) / 2 << endl;
	return 0;
}

