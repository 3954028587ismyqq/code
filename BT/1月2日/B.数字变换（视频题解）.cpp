#include <iostream>
#include <cstring>
using namespace std;


int dp[1000010];
//int get(int x) {
//	if (x <= 9) return x;
//	return (x % 9) + (x / 10 % 9 > x / 10)
//}
int main() {
	for (int i = 1; i <= 100; i++) {
		if (i <= 9) dp[i] = i;
		else dp[i] = (dp[i / 10] + dp[i % 10]) % 10;
		cout << i << " " << dp[i] << endl;
	}
	return 0;
}
