#include <iostream>
using namespace std;


long long cnt = 0;
int n, sx, sy, ex, ey;
int t[100010];
int k[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> t[i] >> k[i];
	cin >> sx >> sy >> ex >> ey;
	for (int i = 1; i <= n; i++) {
		if (t[i] == 1 && (sx <= k[i] && k[i] <= ex)) cnt++;
		if (t[i] == 2 && (sy <= k[i] && k[i] <= ey)) cnt++;
	}
	cout << cnt << endl;
	return 0;
}
