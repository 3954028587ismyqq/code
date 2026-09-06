#include <algorithm>
#include <sstream>
#include <iostream>
#include <cstring>
#include <vector>
#include <tuple>
#include <set>
using namespace std;


int m, n;
string line;
int d[510][110];
vector<int> route[110];
vector<int> transfer[510];
set<tuple<int, int, int>> min_heap;
struct node {
	int v, w;
	node() {
	
	}
	node(int vv, int ww) {
		v = vv;
		w = ww;
	}
};
int main() {
//	freopen("test.in", "r", stdin);
	memset(d, 0x3f, sizeof(d));
	cin >> m >> n;
	getline(cin , line);
	for (int i = 1; i <= m; i++) {
		int node;
		getline(cin , line);
		istringstream s(line);
		while (s >> node) {
			route[i].push_back(node);
			transfer[node].push_back(i);
		}
	}
	for (const int& start : transfer[1]) {
		min_heap.insert({0, 1, start});
		d[1][start] = 0;
	}
	while (min_heap.size()) {
		auto[dis, id, bus] = *min_heap.begin();
		min_heap.erase(min_heap.begin());
//		printf("\033[33mGet top (%d, %d, %d)\033[0m\n", dis, id, bus);
		bool f = 0;
		for (const int& v : route[bus]) {
			if (f) {
				if (dis < d[v][bus]) {
					auto f = min_heap.find({d[v][bus], v, bus});
					if (f != min_heap.end()) {
						min_heap.erase(f);
					}
					d[v][bus] = dis;
					min_heap.insert({dis, v, bus});
//					printf("update %d %d = %d\n", v, bus, dis);
				}
			} else {
				if (v == id) f = 1;
			}
		}
		for (const int& b : transfer[id]) {
			if (dis + 1 < d[id][b]) {
				auto f = min_heap.find({dis, id, b});
				if (f != min_heap.end()) {
					min_heap.erase(f);
				}
				d[id][b] = dis + 1;
				min_heap.insert({dis + 1, id, b});
//				printf("update %d %d = %d\n", id, b, dis + 1);
			}
		}
//		for (int i = 1; i <= n; i++) {
//			for (int j = 1; j <= m; j++) {
//				if (d[i][j] >= 1061109567) printf("\033[31minf\t\033[0m");
//				else printf("\033[32m%d\t\033[0m", d[i][j]);
//			}
//			cout << endl;
//		}
//		cout << endl;
	}
	int ans = 0x3fffffff;
	for (const int& it : transfer[n]) {
		ans = min(ans, d[n][it]);
	}
	cout << ans << endl;
	return 0;
}
