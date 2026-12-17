#include <stdio.h>
#include <iostream>
#include <list>
#include <vector>
using namespace std;


int n, m, q, ans = 0;
class node;
int vis[20005];
vector<node> nodes;
class node {
	public:
		list<int> chs;
		int id;
		bool dfs(int v) {
			if (this->id == v){
				return true;
			}
			bool ans = false;
			vis[this->id] = true;
			for (auto&& ch : this->chs) {
				if (!vis[ch]) {
					ans = ans || nodes[ch].dfs(v);
				}
			}
			vis[this->id] = false;
			return ans;
		}
};
int main() {
	cin >> n >> m >> q;
	nodes.resize(n + 1);
	for (int i = 1; i <= n; i++) {
		nodes[i] = node();
		nodes[i].id = i;
	}
	for (int i = 1; i <= m; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
		nodes[u].chs.push_back(v);
		nodes[v].chs.push_back(u);
	}
	for (int i = 1; i <= q; i++) {
		int x, y;
		scanf("%d %d", &x, &y);
		printf("%c\n", (nodes[x].dfs(y) ? 'Y' : 'N') );
	}
	return 0;
}
/*
5 3 3 
2 5 
2 3 
4 5 
2 3 
3 5 
1 5

 */
