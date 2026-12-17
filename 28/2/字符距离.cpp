#include <algorithm>
#include <iostream>
#include <stdio.h>
#include <string>
using namespace std;


string a, b;
int lena, lenb, k;
int dp[2005][2005];
int main() {
	cin >> a >> b >> k;
	lena = a.size();
	lenb = b.size();
	a = " " + a;
	b = " " + b;
	dp[0][0] = 0;
	for (int i = 1; i <= lena; i++) {
//		cout << int(a[i]) << " ";
		dp[i][0] = i * k;
	}
//	cout << endl;
	for (int i = 1; i <= lenb; i++) {
//		cout << int(b[i]) << " ";
		dp[0][i] = i * k;
	}
//	cout << endl;
	for (int i = 1; i <= lena; i++) {
		for (int j = 1; j <= lenb; j++) {
			int t1, t2, t3;
			t1 = dp[i - 1][j - 1] + abs(a[i] - b[j]);
			t2 = dp[i - 1][j] + k;
			t3 = dp[i][j - 1] + k;
			dp[i][j] = min(t1, min(t2, t3));
		}
	}
//	cout << endl;
//	for (int i = 0; i <= lena; i++) {
//		for (int j = 0; j <= lenb; j++) {
//			cout << dp[i][j] << "\t";
//		}
//		cout << endl;
//	}
//	cout << endl;
	cout << dp[lena][lenb] << endl;
	return 0;
}

