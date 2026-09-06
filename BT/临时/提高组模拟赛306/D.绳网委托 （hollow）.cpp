#include <unordered_set>
#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;


uint64_t n, j;
bool id[200010];
unordered_set<int> us;
uint64_t dp[200010][2];
uint64_t lf, f, lm, m, k;
vector<tuple<uint64_t, int, int>> v;
int main() {
//	freopen("hollow.in", "r", stdin);
//	freopen("hollow.out", "w", stdout);
	cin >> n;
	lf = 0x3fffffff;
	for (int i = 1; i <= n + 1; i++) {
		if (i > n) f = 2;
		else cin >> f >> m;
		if (f == lf) m += lm;
		else {
//			cout << "####" << lf << " " << lm << endl;
			v.emplace_back(lm, lf, j + 1);
			j = v.size();
			dp[j][0] = dp[j - 1][0] + (lf == 0 ? lm : 0);
			dp[j][1] = (lf == 1 ? max(dp[j - 1][0], dp[j - 1][1]) + lm : dp[j - 1][1]);
			// 1:此状态由0转来,  0:此状态由1转来
			id[j] = (lf == 1) && (dp[j - 1][0] >= dp[j - 1][1]);
		}
		lf = f, lm = m;
	}
	j = v.size();
	if (dp[j][0] >= dp[j][1]) {
		k = dp[j][0];
		for (int t = v.size() - 1; t >= 0; t--) {
			auto[m, f, i] = v[t];
			if (f == 0) us.insert(i);
		}
	} else {
		k = dp[j][1];
		for (int t = v.size() - 1; t >= 0; t--) {
			auto[m, f, i] = v[t];
			if (f == 1) {
				us.insert(i);
				if (id[i] == 1) {
					for (; t >= 0; t--) {
						auto[m, f, i] = v[t];
						if (f == 0) us.insert(i);
					}
				}
			}
		}
	}
	cout << k << "\n";
	sort(v.rbegin(), v.rend());
	for (auto[m, f, i] : v) {
		if (us.find(i) == us.end()) {
			k += m;
			cout << k << "\n";
		}
	}
	for (uint64_t i = 1; i <= us.size() - 1; i++) {
		cout << k << "\n";
	}
	return 0;
}
