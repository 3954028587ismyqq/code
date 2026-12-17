#include <algorithm>
#include <cstring>
#include <iostream>
#include <vector>
#include <deque>
using namespace std;

const int N = 1010, M = 20010;

int n, m, k;
int dist[N];
deque<int> q;
bool st[N];
vector<pair<int, int>> g[N];

bool check(int bound) {
	memset(dist, 0x3f, sizeof dist);
	memset(st, 0, sizeof st);
	
	q.push_back(1);
	dist[1] = 0;
	
	while (q.size()) {
		int t = q.front();
		q.pop_front();
		
		if (st[t]) continue;
		st[t] = true;
		
		for (auto [j, w] : g[t]) {
			int x = w > bound;
			if (dist[j] > dist[t] + x) {
				dist[j] = dist[t] + x;
				if (!x) q.push_front(j);
				else q.push_back(j);
			}
		}
	}
	
	return dist[n] <= k;
}

int main() {
	cin >> n >> m >> k;
	while (m--) {
		int a, b, c;
		cin >> a >> b >> c;
		g[a].push_back({b, c});
		g[b].push_back({a, c});
	}
	
	int l = 0, r = 1e6 + 1;
	while (l < r) {
		int mid = l + r >> 1;
		if (check(mid)) r = mid;
		else l = mid + 1;
	}
	
	if (r == 1e6 + 1) cout << -1 << endl;
	else cout << r << endl;
	
	return 0;
}

