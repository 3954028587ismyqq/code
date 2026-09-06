#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<cstring>
using namespace std;
const int MAXN = 1500000;
int N, l, C, R, p[MAXN], Ans;
int Q[MAXN], h, t;
char s[MAXN];
int main() {
	cin >> N;
	char ch = getchar();
	while (ch > 'z' || ch < 'a') ch = getchar();
	s[++l] = '#';
	while (ch >= 'a' && ch <= 'z') {
		s[++l] = ch;
		s[++l] = '#';
		ch = getchar();
	}
	for (int i = 1; i <= l; i++) {
		if (i < R) {
			p[i] = min(p[C * 2 - i], R - i);
			while (t - h > 100 || ((i - Q[h]) * 2 > p[Q[h]] && h < t)) h++;
			for (int j = h; j <= t; j++)
				if (s[i] == '#' && s[Q[j]] == '#' && i - Q[j] + 1 <= p[i])
					Ans = max(Ans, (i - Q[j]) * 2);
		} else p[i] = 1;
		while (s[i - p[i]] == s[i + p[i]] && i - p[i] >= 1 && i + p[i] <= l) p[i]++;
		if (i + p[i] > R) R = i + p[i], C = i, Q[++t] = i;
	}
	printf("%d\n", Ans);
	return 0;
}


