#include <iostream>
using namespace std;


int N, V, top = 0;
int n[110], c[110], w[110];
int nc[1000], nw[1000];
int dp[5010];
int main() {
	cin >> N >> V;
	for (int i = 1; i <= N; ++i) {
		cin >> w[i] >> c[i] >> n[i];
	}
	for (int i = 1; i <= N; i++) {
		int cnt = 1;
		while (cnt <= n[i]) {
			n[i] -= cnt;
			top++;
			nc[top] = cnt * c[i];
			nw[top] = cnt * w[i];
			cnt *= 2;
		}
		if (n[i]) {
			top++;
			nc[top] = n[i] * c[i];
			nw[top] = n[i] * w[i];
		}
	}
	for (int i = 1; i <= top; i++) {
		for (int j = V; j >= nc[i]; j--) {
			dp[j] = max(dp[j], dp[j - nc[i]] + nw[i]);
		}
	}
	cout << dp[V] << endl;
	return 0;
}
