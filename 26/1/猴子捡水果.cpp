#include <iostream>
using namespace std;


long long dp[105][105];
int main() {
	long long n, cx, cy;
	// n, m 是棋盘大小，cx, cy 是马的位置
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		for (long long j = 1; j <= i; j++) {
			cin >> dp[i][j];
		}
	}
	for (long long i = n; i >= 1; i--) {
		for (long long j = 1; j <= i; j++) {
			if (i == n) {
				continue;
			} else {
				dp[i][j] += max(dp[i + 1][j + 1], dp[i + 1][j]);
			}
		}
//		for (long long i = 1; i <= n; i++) {
//			for (long long j = 1; j <= i; j++) {
//				cout << dp[i][j] << "\t";
//			}
//			cout << endl;
//		}
//		cout << endl;
	}
	cout << dp[1][1] << endl;
	return 0;
}
/*
5
7 
3 5 
9 0 7 
7 2 8 5 
6 4 8 9 1 

7
10	12
19	12	19
26	21	27	24
32	30	35	36	25

36 
25	29 
22	17	24 
13	10	17	14 
6	4	8	9	1 
*/
