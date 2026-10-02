#include <iostream>
#include <vector>
#include <set>
using namespace std;


int n, m, ans;
int a[100010];
int b[100010];
int d[100010];
vector<int> e[100010];
set<pair<int, int>, greater<pair<int, int>>> pq;
bool ok[]{1, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 1, 1, 1, 0};
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i] >> b[i];
		if (b[i] == 0) {
			a[0] = a[i];
			n--, i--;
			continue;
		}
		for (int j = 0; j < i; j++) {
			if ((b[i] - b[j]) >= 18 || ok[b[i] - b[j]]) {
				e[j].push_back(i);
//				printf("%d ==> %d\n", j, i);
			}
		}
	}
	ans = d[0] = a[0];
	pq.insert({a[0], 0});
	while (pq.size()) {
		auto[s, u] = (*pq.begin());
		pq.erase(pq.begin());
		for (int v : e[u]) {
			if (d[v] < s + a[v]) {
				auto t = pq.find({d[v], v});
				if (t != pq.end()) pq.erase(t);
				d[v] = s + a[v];
				pq.insert({d[v], v});
				ans = max(ans, d[v]);
			}
		}
	}
	cout << ans << endl;
	return 0;
}
