#include <iostream>
using namespace std;


struct Trie {
	int tot = {};
	int cnt[1010] = {};
	int ch[1010][2] = {};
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
		for (int i = 30; i >= 0; i--) {
			if (!ch[p][(x >> i) & 1]) {
				return 0;
			}
			p = ch[p][(x >> i) & 1];
		}
		return cnt[p];
	}
};
Trie T;
int n, m, x;
int main() {
	scanf("%d%d" ,&n, &m);
	while (n--) {
		scanf("%d", &x);
		T.insert(x);
	}
	while (m--) {
		scanf("%d", &x);
		if (T.find(x) != 0) {
			printf("YES\n");
		} else {
			printf("NO\n");
		}
	}
	return 0;
}
