#include <stdio.h>
#include <iostream>
#include <vector>
using namespace std;


int n, m, ans = 0;
bool vis[2005];
class node;
struct p {
	int v;
	int w;
	p(int v, int w) {
		this->v = v;
		this->w = w;
	}
};
vector<node> nodes;
class node {
	public:
		vector<p> ps;
		int id;
		void go(int fa) {
			printf("%d ", this->id);
			p temp = p(0, 1e9);
			for (auto&& it : this->ps) {
				if (nodes[it.v].id == fa) {
					continue;
				}
				if (it.w < temp.w) {
					temp = it;
				} else if (it.w == temp.w && nodes[it.v].id < this->id) {
					temp = it;
				}
			}
			if (temp.v==0 || vis[temp.v]) {
				return;
			}
			vis[this->id] = true;
			nodes[temp.v].go(this->id);
		}
};
int main() {
	cin >> n >> m;
	nodes.resize(n + 1);
	for (int i = 1; i <= n; i++) {
		nodes[i] = node();
		nodes[i].id = i;
	}
	for (int i = 1; i <= m; i++) {
		int u, v, w;
		scanf("%d %d %d", &u, &v, &w);
		nodes[u].ps.push_back(p(v, w));
		nodes[v].ps.push_back(p(u, w));
	}
	nodes[1].go(0);
	cout << endl;
	return 0;
}
/*
5 4
2 3
4 1
5 2
2 2
 */
