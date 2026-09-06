#include <unordered_map>
#include <iostream>
#include <queue>
using namespace std;


int t, a, b;
queue<int> q;
unordered_map<int, bool> vis;
int main() {
	cin >> t >> a >> b;
	q.push(0);
	vis[0] = 1;
	while (q.size()) {
		int v = q.front();
		q.pop();
		if (!vis[v + a]) q.push(v + a);
	}
	return 0;
}
