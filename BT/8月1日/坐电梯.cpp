#include <iostream>
using namespace std;


int c;
int t;
int ans = 0, sum = 0;
int cnt[5];
int main() {
	while (cin >> c) {
		cnt[c]++;
	}
	ans = cnt[4];
	cnt[4] = 0;

	ans += cnt[2] >> 1;
	cnt[2] %= 2;
	
	ans += cnt[3];
	cnt[1] -= cnt[3];
	
	if (cnt[2] & 1) {
		ans += cnt[2];
		cnt[1] -= cnt[2] << 1;
	}
	
	ans += cnt[1] >> 2;
	ans += cnt[1] & 3;
	
	cout << ans << endl;
	return 0;
}
