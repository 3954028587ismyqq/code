#include<bits/stdc++.h>
using namespace std;
const int N = 2e5 + 10;


int n;
int a[N];
int dp[N][2];
int main(){
	cin >> n;
	for(int i = 1; i <= n; i++){
		cin >> a[i];
	}
	for(int i = 1; i <= n; i++){
		dp[i][1] = dp[i - 1][0] + a[i];
		dp[i][0] = max(dp[i - 1][1], dp[i - 1][0]);
	}
	cout << max(dp[n][0], dp[n][1]);
	return 0; 
}

