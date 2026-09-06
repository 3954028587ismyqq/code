#include <iostream>
using namespace std;


int n, v = 0, p;
int a[100];
bool dp[20000005];
int main(){
	cin >> n >> p;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		v += a[i];
	}
	dp[0] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = v; j >= a[i]; j--) {
			dp[j] |= dp[j - a[i]];
		}
	}
	for (int i = 0; p + i <= v; i++) {
		if (dp[p + i]) {
			cout << i << endl;
			return 0;
		}
	}
	return 0;
}
