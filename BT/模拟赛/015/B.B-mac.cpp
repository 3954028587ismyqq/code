#include <iostream>
#include <vector>
using namespace std;


int n;
// 第i个节点，有/没有机器人
int dp[500010][2];
vector<int> e[500010];
void dfs(int u, int fa) {
	
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	return 0;
}
