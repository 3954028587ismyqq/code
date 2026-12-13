#include <unordered_set>
#include <iostream>
#include <cstring>
using namespace std;


int s[110];
int h[110];
int k, n, r;
int f[10010];
int sg(const int& x) {
	if (f[x] >= 0) return f[x];
	unordered_set<int> t;
	for (int i = 1; i <= k; i++) {
		if (x >= s[i]) {
			t.insert(sg(x - s[i]));
		}
	}
	for (int i = 0; ; i++) {
		if (!t.count(i)) {
			return f[x] = i;
		}
	}
}
int main() {
	memset(f, -1, sizeof(f));
	cin >> k;
	for (int i = 1; i <= k; i++) {
		cin >> s[i];
	}
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> h[i];
		r ^= sg(h[i]);
	}
	cout << (r ? "Yes" : "No") << endl;
	return 0;
}
