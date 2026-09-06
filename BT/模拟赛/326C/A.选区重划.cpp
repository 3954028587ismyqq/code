#include <iostream>
using namespace std;

const int INF = 1e9;


int n, k;
string s;
int q[300010];
int dp[300010];
int sum[300010];
int head, tail;
int main() {
	cin >> n >> k >> s;
	for (int i = 1; i <= n; i++) {
		sum[i] = sum[i - 1] + (s[i - 1] == 'H' ? 1 : -1);
	}
	for (int i = 0; i <= n; i++)
		dp[i] = INF;
	dp[0] = 0;
	q[tail++] = 0;
	for (int i = 1; i <= n; i++) {
		while (head < tail && q[head] < i - k) {
			head++;
		}
		dp[i] = dp[q[head]] + (sum[i] - sum[q[head]] <= 0);
		while (head < tail) {
			int j = q[tail - 1];
			if (dp[j] > dp[i] || (dp[j] == dp[i] && sum[j] >= sum[i]))
				tail--;
			else
				break;
		}
		q[tail++] = i;
	}
	cout << dp[n] << endl;
	return 0;
}


