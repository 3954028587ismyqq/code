#include <iostream>
#include <queue>
using namespace std;
using node = pair<int, int>;


bool flag;
int h[10010];
int t[10010];
deque<int> lh;
int near[10010];
int lt, ans, n, m, j;
priority_queue<node, vector<node>, greater<node>> pq;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> h[i];
		pq.push({h[i], i});
	}
	cin >> m;
	for (int i = 1; i <= m; i++) {
		cin >> t[i];
		pq.push({t[i], -i});
	}
	lt = 0;
	while (!pq.empty()) {
		auto[pos, i] = pq.top();
		pq.pop();
		if (i > 0) { // ·¿ÎÝ
//			printf("\033[32mpos:%d   i:%d\n\033[0m", pos, i);
			lh.push_back(i);
			if (lt) near[i] = pos - lt;
		} else { // ¹©Å¯
			i = -i;
//			printf("\033[31mpos:%d   i:%d\n\033[0m", pos, i);
			lt = pos;
			while (!lh.empty()) {
				j = lh.front();
				near[j] = min(near[j], lt - h[j]);
				lh.pop_front();
			}
		}
//		printf("\033[33m\tqueue[%d]:  ", lh.size());
//		for (int it : lh) printf("(%d|h[%d]) ", h[j], j);
//		printf("\n\033[0m");
	}
	for (int i = 1; i <= n; i++) {
		ans = max(ans, near[i]);
	}
	cout << ans << endl;
	return 0;
}
