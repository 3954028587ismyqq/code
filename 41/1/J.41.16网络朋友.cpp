#include <unordered_map>
#include <iostream>
using namespace std;


int u, v;
int n, id;
string a, b;
int fa[100010];
int cnt[100010];
unordered_map<string, int> mp;
inline int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n * 2; i++) {
		fa[i] = i;
		cnt[i] = 1;
	}
	id = 0;
	for (int i = 1; i <= n; i++){
		cin >> a >> b;
		if (mp.find(a) != mp.end()) u = mp[a];
		else u = mp[a] = ++id;
		if (mp.find(b) != mp.end()) v = mp[b];
		else v = mp[b] = ++id;
//		cout << u << " " << v << endl;
		u = find(u);
		v = find(v);
//		cout << u << " " << v << endl;
		if (u != v) {
			fa[u] = v;
			cnt[v] += cnt[u];
		}
//		cout << cnt[v] << " " << cnt[u] << endl;
		cout << cnt[v] << endl;
	}
	return 0;
}
