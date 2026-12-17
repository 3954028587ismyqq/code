#include <iostream>
#include <vector>
using namespace std;


int t, n, m;
vector<int> e[200010];
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n - 1; i++) {
			int u, v;
			cin >> u >> v;
			e[min(u, v)].push_back(max(u, v));
			if (e[min(u, v)].size() > 1) {
				m = 1;
			}
		}
		if (m == 1) {
			cout << 2 << endl;
		} else {
			cout << 1 << endl;
		}
	}
}
