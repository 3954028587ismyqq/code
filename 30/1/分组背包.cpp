#include <iostream>
#include <vector>
using namespace std;

int dp[1010], n[21];
vector<int> w[21], c[21];

int main() {
	int K, V;
	cin >> K >> V;
	for (int i = 1; i <= K; i++) {
		cin >> n[i];
		for (int j = 0; j < n[i]; j++) {
			int worth, cost;
			cin >> worth >> cost;
			w[i].push_back(worth);
			c[i].push_back(cost);
		}
	}
	dp[0] = 0;
	for (int i = 1; i <= K; i++) {
		for (int j = 1; j <= V; j++) {
			for (int k = 0; k <= n[i]; k++) {
				if (c[i][k] <= j) {
					dp[j] = max(dp[j], dp[j - c[i][k]] + w[i][k]);
				}
			}
		}
	}
	cout << dp[V] << endl;
	return 0;
}
