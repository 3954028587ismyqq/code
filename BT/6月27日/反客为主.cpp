#include <iostream>
#include <vector>
using namespace std;


int n, m;
int a, b;
vector<pair<int, int>> v;
vector<int> dp;
int main() {
	cin >> n >> m;
	v.resize(m);
	for (int i = 0; i < m; i++) {
		cin >> a >> b;
		v[i] = make_pair(a, b);
	}
	dp.resize(n + 1);
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j < m; j++) {
			auto [a, b] = v[j];
			if (i > a) {
				dp[i] = max(dp[i], dp[i - (a - b)] + (a - b));
			}
		}
	}
	cout << n - dp[n] << endl;
	return 0;
}
