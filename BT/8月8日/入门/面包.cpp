#include <iostream>
using namespace std;


long long n;
long long x, y;
long long ans;
long long dir[6][2] {
	{5, 0},
	{4, 1},
	{3, 1},
	{2, 2},
	{1, 2},
	{0, 3}
};
int main() {
	cin >> n;
	while (n--) {
		ans = 0x3fffffff;
		cin >> x >> y;
		for (long long i = 0; i < 6; i++) {
			ans = min(ans, dir[i][0] * x + dir[i][1] * y);
		}
		cout << ans << endl;
	}
	return 0;
}
