#include <unordered_set>
#include <iostream>
#include <cstring>
using namespace std;


int s[110];
int h[110];
int n, r;
int f[10010];
int sg(const int& x) {
	if (f[x] != -1) return f[x];
	unordered_set<int> t;
	for (int i = 0; i < x; i++) {
		for (int j = 0; j <= i; j++) {
			t.insert(sg(i) ^ sg(j));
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
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> h[i];
		r ^= sg(h[i]);
	}
	cout << (r ? "Yes" : "No") << endl;
	return 0;
}
