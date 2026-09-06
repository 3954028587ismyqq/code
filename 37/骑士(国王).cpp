#include <iostream>
#include <vector>
using namespace std;


long long n, m;
vector<long long> state;
vector<long long> head[1 << 10];
long long cnt[1 << 10];
long long dp[15][120][1 << 10];
bool is_no1(long long x) { // 是否有相邻的一
	return !(x & (x << 1));
}
long long count(long long x) {
	long long ret = 0;
	for (long long i = 0; i < n; i++) ret += ((x >> i) & 1);
	return ret;
}
int main() {
	cin >> n >> m;
	for (long long i = 0; i < (1 << n); i++) {
		if (is_no1(i)) {
			state.push_back(i);
			cnt[i] = count(i);
		}
	}
	for (long long i = 0; i < (long long)state.size(); i++) {
		for (long long j = 0; j < (long long)state.size(); j++) {
			long long a = state[i], b = state[j];
			if ((a & b) == 0 && is_no1(a | b)) {
				head[i].push_back(j);
			}
		}
	}
	dp[0][0][0] = 1;
	for (long long i = 1; i <= n + 1; i++) {
		for (long long j = 0; j <= m; j++) {
			for (long long k = 0; k < (long long)state.size(); k++) {
				long long num = cnt[state[k]];
				if (j < num) continue;
				for (const long long& x : head[k]) {
					dp[i][j][k] += dp[i - 1][j - num][x];
				}
			}
		}
	}
	cout << dp[n + 1][m][0] << endl;
	return 0;
}
/*
 1001101010
& 100110101
-----------
 0000100000
*/
