#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <queue>
using namespace std;


int n, sum;
int a[110];
queue<int> q;
unordered_set<int> ans;
unordered_set<int> vis;
unordered_map<int, unordered_map<int, int>> dp;
void dfs() {
	for (int i = 1; i <= n; i++) {
		if (vis.find(a[i]) == vis.end()) {
			vis.insert(a[i]);
			sum += a[i];
			if (sum > 0 && ans.find(sum) == ans.end()) {
				ans.insert(sum);
				dfs();
			}
			sum -= (a[i] << 1);
			if (sum > 0 && ans.find(sum) == ans.end()) {
				ans.insert(sum);
				dfs();
			}
			sum += a[i];
			vis.erase(vis.find(a[i]));
		}
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	sum = 0;
	dfs();
	cout << ans.size() << endl;
	return 0;
}
