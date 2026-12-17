#include <iostream>
#include <tuple>
#include <cmath>
using namespace std;


int g, n, cnt;
tuple<int, int, int> a[100010];
tuple<int, int, int> b[100010];
int main() {
	cin >> g >> n;
	for (int i = 1; i <= g; i++) {
		auto&[x, y, t] = a[i];
		cin >> x >> y >> t;
	}
	cnt = n;
	for (int i = 1; i <= n; i++) {
		auto&[x, y, t] = b[i];
		cin >> x >> y >> t;
		for (int j = 1; j <= g; j++) {
			auto&[x2, y2, t2] = a[i];
			int dx, dy, dt;
			dx = abs(x - x2);
			dy = abs(y - y2);
			dt = abs(t - t2);
			if (sqrt(dx * dx + dy * dy) < dt) {
				cnt--;
				break;
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
