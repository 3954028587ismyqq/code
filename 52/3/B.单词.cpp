#include <iostream>
#include <cstring>
#include <cstdio>
#include <queue>
using namespace std;


int mp[205];
int cnt[205];
int b[1000205];
char a[1000005];
int n, len, all;
queue<int> d;
namespace AC {
	int tot;
	int p;
	int val[1000005];
	int last[1000005];
	int fail[1000005];
	int s[1000005][26];
	void insert(int k) {
		p = 0;
		len = strlen(a);
		for (int i = 0; i < len; i++) {
			b[all + i] = a[i];
		}
		all += len;
		b[all++] = '#';
		for (int i = 0; i < len; i++) {
			if (!s[p][a[i] - 'a']) {
				s[p][a[i] - 'a'] = ++tot;
			}
			p = s[p][a[i] - 'a'];
		}
		if (!val[p]) {
			val[p] = k;
		}
		mp[k] = val[p];
	}
	void build() {
		for (int i = 0; i < 26; i++)
			if (s[0][i])
				d.push(s[0][i]);
		while (!d.empty()) {
			p = d.front();
			d.pop();
			for (int i = 0; i < 26; i++) {
				int v = s[p][i];
				if (v) {
					fail[v] = s[fail[p]][i];
					last[v] = val[fail[v]] ? fail[v] : last[fail[v]];
					d.push(v);
				} else {
					s[p][i] = s[fail[p]][i];
				}
			}
		}
	}
	void query() {
		p = 0;
		for (int i = 0; i < all; i++) {
			if (b[i] == '#') {
				p = 0;
				continue;
			}
			p = s[p][b[i] - 'a'];
			if (val[p]) {
				cnt[val[p]]++;
			}
			int v = last[p];
			while (v) {
				cnt[val[v]]++;
				v = last[v];
			}
		}
		for (int i = 1; i <= n; i++)
			printf("%d\n", cnt[mp[i]]);
	}
};
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		scanf("%s", a);
		AC::insert(i);
	}
	AC::build();
	AC::query();
	return 0;
}

