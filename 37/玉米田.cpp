#include <iostream>
#include <vector>
using namespace std;


int n, m, v = 0;
vector<int> state;
vector<int> head[1 << 15];
int w[15];
int dp[15][1 << 15];
bool is_no1(int x) { // 是否有相邻的一
	return !(x & (x << 1));
}
int count(int x) {
	int ret = 0;
	for (int i = 0; i < n; i++) ret += ((x >> i) & 1);
	return ret;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j < m; j++) {
			int t;
			cin >> t;
			w[i] += !t * (1 << j);
		}
	}
	for (int i = 0; i < (1 << m); i++) {
		if (is_no1(i)) {
			state.push_back(i);
		}
	}
	for (int i = 0; i < (int)state.size(); i++) {
		for (int j = 0; j < (int)state.size(); j++) {
			int a = state[i], b = state[j];
			if ((a & b) == 0) {
				head[i].push_back(j);
			}
		}
	}
	dp[0][0] = 1;
	for (int i = 1; i <= n + 1; i++) {
		for (int j = 0; j < (int)state.size(); j++) {
			if (!(state[j] & w[i])) {
				for (const int& k : head[j]) {
					dp[i][j] = (dp[i][j] + dp[i - 1][k]) % (int)1e8;
				}
			}
		}
	}
	cout << dp[n + 1][0] << endl;
	return 0;
}
