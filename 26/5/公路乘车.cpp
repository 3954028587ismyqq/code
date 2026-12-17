#include <iostream>
using namespace std;


int n;
int v[11], dp[505];
int main() {
	for (int i = 1; i <= 10; i++) {
		cin >> v[i];
	}
	cin >> n;
	for (int i = 1; i <= n; i++) {
		dp[i] = 1e9;
		for (int j = 1; j <= min(i, 10); j++) {
			dp[i] = min(dp[i], dp[i - j] + v[j]);
		}
	}
	cout << dp[n] << endl;
	return 0;
}
/*
1	2	3	4	5	6	7	8	9	10
10	155	102	22	57	350	466	440	87	439
99


*/
