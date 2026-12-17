#include <stdio.h>
#include <iostream>
#include <list>
#include <vector>
using namespace std;


int n;
class node;
vector<node> nodes;
class node {
	public:
		list<int> chs;
		int fa;
		int id;
		int size() {
			int len = 1; //自己也要计算
			for (auto&& ch : this->chs) {
				if(ch == fa){
					continue;
				}
				nodes[ch].fa = this->id;
				len += nodes[ch].size();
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
		nodes[v].chs.push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		printf("%d %d\n", i, nodes[i].size());
	}
	return 0;
}
/*
5
2 1
5 1
4 1
3 2
*/
