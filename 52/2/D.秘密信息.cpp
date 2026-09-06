#include <iostream>
using namespace std;


struct Trie {
	int tot = 0;
	int cn[500010];
	int cnt[500010];
	int ch[500010][2];
	inline void insert(const int* a, const int& n) {
		int p = 0;
		for (int i = 1; i <= n; i++) {
			if (!ch[p][a[i]]) {
				ch[p][a[i]] = ++tot;
			}
			p = ch[p][a[i]];
			cn[p]++;
		}
		cnt[p]++, cn[p]--;
	}
	inline int find(const int* a, const int& n) {
		int p = 0, ans = 0;
		for (int i = 1; i <= n; i++) {
			if (!ch[p][a[i]]) {
				return ans;
			}
			p = ch[p][a[i]];
			ans += cnt[p];
		}
		return ans + cn[p];
	}
};
Trie t;
int n, m, k;
int a[10010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> k;
		for (int i = 1; i <= k; i++) {
			cin >> a[i];
		}
		t.insert(a, k);
	}
	for (int i = 1; i <= m; i++) {
		cin >> k;
		for (int i = 1; i <= k; i++) {
			cin >> a[i];
		}
		cout << t.find(a, k) << endl;
	}
	return 0;
}
