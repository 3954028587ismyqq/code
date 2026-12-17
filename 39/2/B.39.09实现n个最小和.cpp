#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;


int n;
int a[1005], b[1005];
struct p {
	int i, j;
	bool operator<(const p& other) const {
		return (a[i] + b[j]) > (a[other.i] + b[other.j]);
	}
};
priority_queue<p, vector<p>> pq;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cin >> b[i];
	sort(a + 1, a + n + 1);
	sort(b + 1, b + n + 1);
	pq.push({1, 1});
	for (int i = 2; i <= n; i++) {
		pq.push({1, i});
		pq.push({i, 1});
	}
	return 0;
}
