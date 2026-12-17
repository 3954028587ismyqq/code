#include <iostream>
#include <deque>
#include <tuple>
using namespace std;


int n, b;
int f[300];
int s[300];
int d[300];
deque<tuple<int, int, int>> q;
int main() {
	cin >> n >> b;
	for (int i = 1; i <= n; i++) cin >> f[i];
	for (int i = 1; i <= b; i++) cin >> s[i] >> d[i];
	q.push_front({1, 0, 1});
	while (!q.empty()) {
		// x: 当前鞋	y: 丢鞋数	id:位置
		auto[x, y, id] = q.front();
//		printf("当前鞋:%d\t丢鞋数:%d\t位置:%d\n", x, y, id);
		q.pop_front();
		if (id == n) {
			cout << y << endl;
			return 0;
		}
		// 走路
		for (int i = id + 1; i <= min(id + d[x], n); i++) {
//			printf("\t尝试: %d f[i]=%d s[x]=%d", i, f[i], s[x]);
			if (s[x] >= f[i]) {
//				printf("\tYes");
				q.push_front({x, y, i});
			}
//			printf("\n");
		}
		if (y < b) {
			// 换鞋
			if (s[x + 1] >= f[id]) {
				q.push_back({x + 1, y + 1, id});
			}
			// 丢鞋
			q.push_back({x, y + 1, id});
		}
	}
	cout << -1 << endl;
	return 0;
}
