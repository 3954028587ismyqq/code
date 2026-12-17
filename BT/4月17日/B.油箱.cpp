#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;


uint64_t n, l, p, cnt;
priority_queue<int> q;
pair<int, int> a[10010];
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		auto&[x, y] = a[i];
		scanf("%d %d", &x, &y);
	}
	sort(a + 1, a + n + 1, [](const auto& x, const auto& y) {
		return x.first > y.first;
	});
	scanf("%d %d", &l, &p);
	a[++n] = {0, 0};
	cnt = 0;
//	printf("\033[32m");
	for (int i = 1; i <= n; i++) {
		auto[des, w] = a[i];
		int dis = l - des;
		q.push(w);
//		printf("Goto %d   des:%d w:%d dis:%d\n", i, des, w, dis);
		if (p < dis) {
//			printf("\tl:%d, p:%d\n", l, p);
			if (q.empty()) {
				printf("-1\n");
				return 0;
			}
			p += q.top();
			q.pop();
			cnt++;
		}
		p -= dis;
		l = des;
	}
//	printf("\033[0m");
	printf("%d\n", cnt);
	return 0;
}
/*
4
15 10
11 5
5 2
4 4
25 10
*/
