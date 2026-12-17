#include <stdio.h>
#include <iostream>
#include <list>
#include <vector>
using namespace std;


int n,m,ans=0;
class node;
int vis[20005];
vector<node> nodes;
class node {
public:
	list<int> chs;
	int id;
	void fill() {
		vis[this->id] = true;
		int len = 1; //自己也要计算
		for (auto&& ch : this->chs) {
			if(!vis[ch]){
				nodes[ch].fill();
			}
		}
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
		int u, v;
		scanf("%d %d", &u, &v);
		nodes[u].chs.push_back(v);
		nodes[v].chs.push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		if(!vis[i]){
			ans++;
			nodes[i].fill();
		}
	}
	cout << ans << endl;
	return 0;
}
/*
5 4
2 3
4 1
5 2
2 2
 */
