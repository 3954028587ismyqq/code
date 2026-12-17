#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;


int n, m;
vector<int> f;
bool mp[1005];
struct p {
	int x, d;
	p(int xx, int dd): x(xx), d(dd) {}
	p(): p(0, 0) {}
};
queue<p> q;
void bfs() {
	p tp;
	int t;
	while (q.size()) {
		tp = q.front();
		q.pop();
		if (tp.x == m) {
			cout << tp.d << endl;
			return ;
		}
		for (auto&& it : f) {
			t = tp.x + it;
//			printf("p(%d, %d) -> p(%d, %d)\tmp[%d] = %s\n", tp.x, tp.d, t, tp.d + 1, t, (mp[t] ? "true" : "false"));
			if (t <= m && !mp[t]) {
				mp[t] = true;
				q.push(p(t, tp.d + 1));
//				printf("push one\n");
			}
		}
//		cout << "q(" << q.size() << "):";
//		for (int i = 0; i < q.size(); i++) {
//			int x, d;
//			x = q.front().x;
//			d = q.front().d;
//			q.push(q.front());
//			q.pop();
//			printf("p(%d %d) ", x, d);
//		}
//		printf("\n");
	}
	cout << "Impossible" << endl;
}
int main() {
//	freopen("test.in", "r", stdin);
	cin >> n >> m;
	f.resize(n);
	for (auto&& it : f) {
		cin >> it; // it可能是负数
	}
	sort(f.rbegin(), f.rend());
	q.push(p());
	bfs();
}
