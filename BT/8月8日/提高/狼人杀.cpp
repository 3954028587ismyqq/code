#include <iostream>
#include <unordered_map>
using namespace std;


int n, m;
unordered_map<int, unordered_map<int, char>> mp;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		int u, v;
		char c;
		cin >> u >> v >> c;
		if (mp[v][u] == (c == 'T' ? 'F' : 'T')) {
			cout << i << endl;
			return 0;
		}
		mp[u][v] = c;
	}
	cout << "Passed" << endl;
	return 0;
}
