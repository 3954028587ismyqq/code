#include <iostream>
using namespace std;

const int mod = 1e9 + 7;


int n, x, ans;
// No.1
// 0 1 2 mex
// 0 1 2 mex x
// No.2
// 0 1 2 mex
// 0 1 2 x mex
// No.3
// 0 1 2 mex . . . 
// 0 1 2 x . . .  mex

// f[i][0]: 当mex为i时
int f[500010][2];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> x;
		// 选或不选
		f[x][0] = (f[x][0] << 1) % mod;
		// 
		if (x <= 1) f[x][0] = (f[x][0] + x) % mod;
		else f[x][0] = (f[x][0] + f[x - 2][1]) % mod;
		// 选或不选
		f[x][1] = (f[x][1] << 1) % mod;
		if (x == 0) f[x][1] = (f[x][1] + 1) % mod;
		else f[x][1] = (f[x][1] + f[x - 1][1]) % mod;
		if (x + 2 <= n)
			f[x + 2][0] = (f[x + 2][0] << 1) % mod;
	}
	for (int i = 0; i <= n; i++) {
		ans = (ans + f[x][0] + f[x][1]) % mod;
	}
	cout << ans << endl;
	return 0;
}
