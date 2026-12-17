#include <stdio.h>
#include <iostream>
#include <list>
#include <vector>
using namespace std;


int n, ans = 0;
class node;
int vis[20005];
vector<node> nodes;
class node {
	public:
		list<int> chs;
		int id;
		int size() {
			int len = 1; //自己也要计算
			for (auto&& ch : this->chs) {
				if (!vis[ch]) {
					len += nodes[ch].size();
				}
			}
			return len;
		}
};
int main() {
	cin >> n;
	nodes.resize(n + 1);
	for (int i = 1; i <= n; i++) {
		nodes[i] = node();
		nodes[i].id = i;
	}
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		scanf("%d %d", &u, &v);
		nodes[u].chs.push_back(v);
	}
	for (int i = 1; i <= n; i++) {
		printf("%d\n", nodes[i].size() - 1);
	}
	return 0;
}
/*
5 4
2 3
4 1
5 2
2 2
 */
