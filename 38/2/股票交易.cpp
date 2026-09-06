#include <cstring>
#include <iostream>
#include <algorithm>
using namespace std;
const int INF = 0x3f3f3f3f, N = 2010;


int t, p, w, cas;
int dp[N][N], ap[N], bp[N], as[N], bs[N];
struct P {
	int num;
	int val;
} q[N];
int main() {
	cin >> cas;
	while (cas--) {
		cin >> t >> p >> w;
		for (int i = 1; i <= t; i++){
			cin >> ap[i] >> bp[i] >> as[i] >> bs[i];
		}
		memset(dp, -INF, sizeof(dp));
		for (int i = 1; i <= w + 1; i++) {
			for (int j = 0; j <= min(as[i], p); j++) {
				dp[i][j] = -j * ap[i];
			}
		}
		for (int i = 2; i <= t; i++) {
			for (int j = 0; j <= p; j++) {
				dp[i][j] = max(dp[i - 1][j], dp[i][j]);
			}
			if (i < w + 2) continue;
			
			int pre = i - w - 1;
			int st = 0, ed = 0;
			for (int j = 0; j <= p; j++) {
				int temp = dp[pre][j] + j * ap[i];
				while (st < ed && temp >= q[ed - 1].val) ed--;
				q[ed].num = j;
				q[ed++].val = temp;
				while (st < ed && j - q[st].num > as[i]) st++;
				dp[i][j] = max(dp[i][j], q[st].val - j * ap[i]);
			}
			
			st = 0, ed = 0;
			for (int j = p; j >= 0; j--) {
				int temp = dp[pre][j] + j * bp[i];
				while (st < ed && temp >= q[ed - 1].val) ed--;
				q[ed].num = j;
				q[ed++].val = temp;
				while (st < ed && q[st].num - j > bs[i]) st++;
				dp[i][j] = max(dp[i][j], q[st].val - j * bp[i]);
			}
		}
		cout << dp[t][0] << endl;
	}
	return 0;
}
