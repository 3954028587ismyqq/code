#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;


uint64_t ans;
uint64_t n, m, v;
priority_queue<uint64_t> pq;
vector<pair<uint64_t, uint64_t>> a;
int main() {
	cin >> n >> m;
	a.resize(n);
	for (auto&[t, x] : a) cin >> t >> x;
	sort(a.begin(), a.end());
	for (auto&[t, x] : a) {
		v += x;
		pq.push(x);
		while (pq.size() && v + t > m) {
			v -= pq.top();
			pq.pop();
		}
		ans = max(ans, (uint64_t)pq.size());
	}
	cout << ans << endl;
	return 0;
}
