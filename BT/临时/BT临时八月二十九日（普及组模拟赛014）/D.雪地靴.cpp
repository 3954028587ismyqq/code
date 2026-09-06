#include <iostream>
#include <deque>
#include <map>
using namespace std;


int n, m;
int a[300];
int h[300], w[300];
deque<pair<pair<int, int>, int>> q;
map<pair<pair<int, int>, int>, bool> mp;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) cin >> h[i] >> w[i];
	q.push_back({{1, 2}, 1});
	while (q.size()) {
		auto [_, l] = q.front();
		auto [x, y] = _;
		q.pop_front();
		if (mp[ {{x, y}, l}]) continue;
		mp[ {{x, y}, l}] = 1;
		if (l == n) {
			cout << x - 1 << endl;
			return 0;
		}
		int top = l + 1;
		while (top <= min(n, l + w[x])) {
			if (a[top] > h[x]) {
				top++;
				continue;
			}
			if (!mp[ {{x, y}, top}]) q.push_front({{x, y}, top});
			top++;
		}
		if (y <= m && h[y] >= a[l] && !mp[ {{y, y + 1}, l}]) q.push_back({{y, y + 1}, l});
		if (y <= m && !mp[ {{x, y + 1}, l}]) q.push_back({{x, y + 1}, l});
	}
	while (true);

	return 0;
}
