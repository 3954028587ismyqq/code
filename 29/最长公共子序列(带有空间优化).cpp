#include <iostream>
using namespace std;


int lena, lenb;
string a, b;
bool f = 0;
int dp[5005][5005];
int main() {
	cin >> a >> b;
	lena = a.size();
	lenb = b.size();
	a = " " + a;
	b = " " + b;
	for (int i = 1; i <= lena; i++) {
		for (int j = 1; j <= lenb; j++) {
			if (a[i] == b[j]) {
				dp[f][j] = dp[1 - f][j - 1] + 1;
			} else {
				dp[f][j] = max(dp[1 - f][j], dp[f][j - 1]);
			}
		}
		f = 1 - f;
	}
	cout << dp[1 - f][lenb] << endl;
	return 0;
}

