#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int S = 1e6+6;
const int X = 2;

struct acm {
	int cnt, c[S][X], d[S], fl[S];
	char s[S];
	int hd, tl, q[S];
	acm() {
		cnt = 1;
		c[0][0] = c[0][1] = 1;
	}
	void insrt() {
		scanf("%s", s);
		int l = strlen(s), v = 1, i;
		for (i = 0; i < l; i++)
			if (c[v][s[i] - '0']) v = c[v][s[i] - '0'];
			else {
				++cnt;
				c[v][s[i] - '0'] = cnt;
				v = cnt;
			}
		++d[v];
	}
	void bldfl() {
		hd = 0;
		tl = 1;
		q[0] = 1;
		int v, i;
		while (hd != tl) {
			v = q[hd];
			++hd;
			if (d[fl[v]])d[v] = 1;
			for (i = 0; i < X; i++) {
				if (c[v][i]) {
					fl[c[v][i]] = c[fl[v]][i];
					q[tl] = c[v][i];
					++tl;
				} else c[v][i] = c[fl[v]][i];
			}
		}
	}
	bool dfs(int v) {
		if (d[v] == -1)return 1;
		if (d[v] != 0)return 0;
		d[v] = -1;
		if (dfs(c[v][0]))return 1;
		if (dfs(c[v][1]))return 1;
		d[v] = -2;
		return 0;
	}
} acm;

int main() {
	int n, i;
	scanf("%d", &n);
	for (i = 1; i <= n; i++)
		acm.insrt();
	acm.bldfl();
	if (acm.dfs(1))printf("TAK\n");
	else printf("NIE\n");
	return 0;
}

