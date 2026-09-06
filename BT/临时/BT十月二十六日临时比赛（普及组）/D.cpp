#include <iostream>
#include <queue>
#include <set>
using namespace std;


long long n, k;
set<long long> s;
bool b[300010];
long long a[300010], st[300010], ed[300010];
priority_queue<long long, vector<long long>, greater<long long>> q;
int main() {
	cin >> n >> k;
	for (long long i = 1; i <= n; i++) cin >> a[i];
	for (long long i = 1; i <= k; i++) {
		ed[i] = a[i];
		q.push(ed[i]);
	}
	for (long long i = k + 1; i <= n; i++) {
		long long x = q.top(); q.pop();
		st[i] = x;
		ed[i] = x + a[i];
		q.push(ed[i]);
	}
	cout << q.top() << endl;
	s.insert(q.top());
	for (long long i = n; i >= 1; i--) {
		if (s.find(ed[i]) != s.end()) {
			s.insert(st[i]);
			if (i <= k) b[i] = 1;
		}
	}
	for (long long i = 1; i <= k; i++) {
		cout << b[i];
	}
	cout << endl;
	return 0;
}
