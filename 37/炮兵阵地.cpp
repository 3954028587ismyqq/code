#include <cstdio>
#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;


long long n, m;
char map[120][30], num[2048], top;
long long stk[2048], cur[2048];
long long dp[3][2048][2048];
bool check(long long x) {
	if (x & (x << 1)) return 0;
	if (x & (x << 2)) return 0;
	return 1;
}
bool fit(long long x, long long k) {
	if (cur[k]&x) return 0;
	return 1;
}
long long count(long long x) {
	long long cnt = 0;
	while (x) {
		cnt++;
		x &= (x - 1);
	}
	return cnt;
}
long long solve() {
	long long ans = 0;
	memset(dp, -1, sizeof(dp));
	for (long long j = 0; j < top; j++) {
		num[j] = count(stk[j]);
		if (fit(stk[j], 1)) {
			dp[1][j][0] = num[j];
			ans = max(ans, dp[1][j][0]);
		}
	}
	for (long long i = 2; i <= n; i++) {
		for (long long j = 0; j < top; j++) {
			if (!fit(stk[j], i)) continue;
			for (long long k = 0; k < top; k++) {
				if (stk[j]&stk[k]) continue;
				for (long long t = 0; t < top; t++) {
					if (stk[j] & stk[t]) continue;
					if (dp[i - 1][k][t] == -1) continue;
					dp[i % 3][j][k] = max(dp[i % 3][j][k], dp[(i - 1) % 3][k][t] + num[j]);
				}
				if (i == n) ans = max(ans, dp[i % 3][j][k]);
			}
		}
	}
	return ans;
}

int main() {
	cin >> n >> m;
	top = 0;
	for (long long i = 0; i < (1 << m); i++) {
		if (check(i)) {
			stk[top++] = i;
		}
	}
	for (long long i = 1; i <= n; i++) {
		scanf("%s", map[i] + 1);
	}
	for (long long i = 1; i <= n; i++) {
		cur[i] = 0;
		for (long long j = 1; j <= m; j++) {
			if (map[i][j] == 'H') {
				cur[i] += (1 << (j - 1));
			}
		}
	}
	cout << solve() << endl;
	return 0;
}
