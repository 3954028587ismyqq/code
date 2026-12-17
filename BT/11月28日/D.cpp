#include <iostream>
#include <unordered_map>
using namespace std;


int n;
unsigned int dp[2000010][2];
unordered_map<int, int> mp {
	{0, 6},
	{1, 2},
	{2, 5},
	{3, 5},
	{4, 4},
	{5, 5},
	{6, 6},
	{7, 3},
	{8, 7},
	{9, 6}
};
int main() {
	cin >> n;
	dp[0][0] = 1;
	for (auto[v, w] : mp) {
		for (int i = w; i <= n; i++) {
			if (v == 0) {
				dp[i][0] = dp[i - w][1] + dp[i - w][0];
			} else {
				dp[i][1] = dp[i - w][1] + dp[i - w][0];
			}
		}
		cout << endl;
	}
	cout << dp[n][1] << endl;
	return 0;
}
