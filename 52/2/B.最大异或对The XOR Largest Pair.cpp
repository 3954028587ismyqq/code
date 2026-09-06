#include <iostream>
using namespace std;


struct Trie {
	int tot = {};
	int cnt[3100001] = {};
	int ch[3100001][2] = {};
	inline void insert(const int& x) {
		int p = 0;
		for (int i = 30; i >= 0; i--) {
			if (!ch[p][(x >> i) & 1]) {
				ch[p][(x >> i) & 1] = ++tot;
			}
			p = ch[p][(x >> i) & 1];
		}
		cnt[p]++;
	}
	inline int find(const int& x) const {
		int p = 0;
		int ans = 0;
		for (int i = 30; i >= 0; i--) {
			if (ch[p][!((x >> i) & 1)]) {
				ans += (1 << i);
				p = ch[p][!((x >> i) & 1)];
			} else {
				p = ch[p][(x >> i) & 1];
			}
		}
		return ans;
	}
};
Trie T;
int n, x;
int ans = 0;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> x;
		T.insert(x);
		ans = max(T.find(x), ans);
	}
	cout << ans << endl;
	return 0;
}
