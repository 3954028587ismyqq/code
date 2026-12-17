#include <iostream>
#include <algorithm>
#include <unordered_set>
using namespace std;


uint64_t v[30010];
uint64_t n, m, x, y, k;
unordered_set<uint64_t> t;
unordered_set<uint64_t> a[30010];
unordered_set<uint64_t> ram[30010];
unordered_set<uint64_t> add[30010];
int main() {
	cin >> n >> m;
	for (uint64_t i = 1; i <= m; i++) {
		cin >> x >> y >> k;
		v[i] = k;
		add[x].insert(i);
		ram[y + 1].insert(i);
	}
	for (uint64_t i = 1; i <= n; i++) {
		for (uint64_t v : add[i]) {
			t.insert(v);
		}
		for (uint64_t v : ram[i]) {
			t.erase(t.find(v));
		}
		a[i] = t;
	}
	sort(a + 1, a + n + 1, [](const auto& x, const auto& y) {
			return x.size() > y.size();
		});
	uint64_t cnt = 0;
	for (uint64_t i = 1; i <= n; i++) {
		bool f = 0;
		for (auto it : a[i]){
			if (v[it] > 0) {
				f = 1;
				break;
			}
		}
		if (f) {
			for (auto it : a[i]){
				v[it]--;
			}
			cnt++;
		}
	}
	cout << cnt << endl;
	return 0;
}
