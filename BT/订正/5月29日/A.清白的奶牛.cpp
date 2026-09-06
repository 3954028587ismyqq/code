#include <iostream>
#include <algorithm>
using namespace std;


long long g, n, ans;
struct point {
	long long x, y, t;
	friend bool operator <(const point tmp1, const point tmp2) {
		return tmp1.t < tmp2.t;
	}
};
point p[100005];
long long tim[100005];
bool check(long long i, long long t, long long x, long long y) {
	return (x - p[i].x) * (x - p[i].x) + (y - p[i].y) * (y - p[i].y) <= (t - p[i].t) * (t - p[i].t);
}
int main() {
	cin >> n >> g;
	for (long long i = 1; i <= n; i++) cin >> p[i].x >> p[i].y >> p[i].t;
	sort(p + 1, p + 1 + n);
	for (long long i = 1; i <= n; i++) tim[i] = p[i].t;
	for (long long i = 1; i <= g; i++) {
		long long x, y, t;
		cin >> x >> y >> t;
		long long pos = lower_bound(tim + 1, tim + 1 + n, t) - tim;
		if (pos == 1) ans += check(pos, t, x, y) ? 1 : 0;
		else if (pos - 1 == n) ans += check(pos - 1, t, x, y) ? 1 : 0;
		else ans += (check(pos, t, x, y) && check(pos - 1, t, x, y)) ? 1 : 0;
	}
	cout << g - ans << endl;
	return 0;
}

