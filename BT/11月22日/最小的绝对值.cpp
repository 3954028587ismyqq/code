#include <bits/stdc++.h>
using namespace std;
#define int long long
int d,ans = LONG_MAX;
signed main(){
	cin >> d;
	for(int x=1;x<=sqrt(d);x++){
		int t = d - x*x;
		int y = sqrt(t);
		ans = min(ans, t-y*y);
		y++;
		ans = min(ans, y*y-t);
	}
	cout << ans << endl;
	return 0;
}
