#include <iostream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <set>
using namespace std;
const int N = 100001;
const int inf = 0x3f3f3f3f;
struct node {
	int v, w;
	node() {
		
	}
	node(int vv, int ww) {
		v = vv;
		w = ww;
	}
};
vector<node> g[N];
int n, m, s;
int d[N];
set<pair<int, int> > min_heap;
bool in_queue[N];
int main() {
	scanf("%d%d%d", &n, &m, &s);
	for (int i = 0; i < m; i++) {
		int u, v, w;
		scanf("%d%d%d", &u, &v, &w);
		g[u].push_back(node(v, w));
	}
	memset(d, 0x3f, sizeof(d));
	d[s] = 0;
	min_heap.insert(make_pair(0, s));
	while (min_heap.size()) {
		int mind = min_heap.begin() -> first; //对 mind 的赋值语句需要补充
		int v = min_heap.begin() -> second; //对 v 的赋值语句需要补充
		min_heap.erase(min_heap.begin());
		for (int i = 0; i < g[v].size(); i++) {
			if (d[g[v][i].v] > d[v] + g[v][i].w) {
				auto f = min_heap.find({d[g[v][i].v], g[v][i].v});
				if (f != min_heap.end()) {
					min_heap.erase(f);
				}
				min_heap.insert({mind + g[v][i].w, g[v][i].v});
				d[g[v][i].v] = min(d[g[v][i].v], mind + g[v][i].w);
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		if (d[i] == 1061109567) cout << -1 << " ";
		else cout << d[i] << " ";
	}
	return 0;
}
