#include <algorithm>
#include <iostream>
#include <cstring>
#include <tuple>
#include <queue>
using namespace std;


int v[110][110];
int x, y, k, m, ans;
queue<tuple<int, int, int>> q;
int main() {
	ans = 0x3fffffff;
	memset(v, 0x3f, sizeof(v));
	cin >> x >> y >> k >> m;
	q.push({0, 0, 0});
	while (!q.empty()) {
		auto[step, a, b] = q.front();
		q.pop();
//		printf("Step%d: ans = min(%d, |m - %d|) \t%d\n", 
//			step, 
//			ans, 
//			a + b, 
//			min({ans, abs(m - (a + b))})
//		);
		ans = min({
			ans, 
			abs(m - (a + b))
		});
		if (v[a][b] <= step || step == k) {
			// 没有进行下去的必要
			continue;
		}
		v[a][b] = step;
		// 倒空
		if (a != 0) q.push({step + 1, 0, b});
		if (b != 0) q.push({step + 1, a, 0});
		// 装满
		if (a != x) q.push({step + 1, x, b});
		if (b != y) q.push({step + 1, a, y});
		// 转移
		if (a != 0 && b != y) { // a -> b
			if (a + b > y) {
				q.push({step + 1, a - (y - b), y});
			} else {
				q.push({step + 1, 0, a + b});
			}
		}
		if (a != x && b != 0) { // b -> a
			if (a + b > x) {
				q.push({step + 1, x, b - (x - a)});
			} else {
				q.push({step + 1, a + b, 0});
			}
		}
	}
	cout << ans << endl;
	return 0;
}
