#include <algorithm>                                                                                                                            
#include <iostream>                                                                                                                            
#include <vector>                                                                                                                            
using namespace std;                                                                                                                            
int n, ans;                                                                                                                            
int t[500010];                                                                                                                            
int w[500010];                                                                                                                            
int len[500010];                                                                                                                            
vector<int> e[500010];                                                                                                                            
inline bool cmp(int x, int y) {                                                                                                                            
	return t[x] * w[y] < t[y] * w[x];                                                                                                                            
}                                                                                                                            
void dfs(int u) {                                                                                                                            
	for (int v : e[u]) {                                                                                                                            
		ans += len[v] * w[v];                                                                                                                            
		w[u] += w[v];                                                                                                                            
		t[u] += t[v];                                                                                                                            
	}                                                                                                                            
	sort(e[u].begin(), e[u].end(), cmp);                                                                                                                            
	int nowt = 0;                                                                                                                            
	for (int v : e[u]) {                                                                                                                            
		ans += nowt * w[v];                                                                                                                            
		nowt += t[v];                                                                                                                            
	}                                                                                                                            
}                                                                                                                            
int main() {                                                                                                                            
	cin >> n;                                                                                                                            
	for (int i = 2; i <= n; i++) {                                                                                                                            
		int fa;                                                                                                                            
		cin >> fa >> len[i];                                                                                                                            
		t[i]= len[i];                                                                                                                            
		e[fa].push_back(i);                                                                                                                            
	}                                                                                                                            
	for (int i = 1; i <= n; i++) {                                                                                                                            
		cin >> w[i];                                                                                                                            
	}                                                                                                                            
	dfs(1);                                                                                                                            
	cout << ans << endl;                                                                                                                            
	return 0;                                                                                                                            
}                                                                                                                            
