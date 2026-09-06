#include <iostream>
using namespace std;

const long long N = 1000010;


long long n, hh = 0, tt = -1;
long long s[N * 2], q[N * 2];
long long p[N], d[N], mark[N];
int main() {
	scanf("%d", &n);
	for (long long i = 1; i <= n; i++) {
		scanf("%d %d", &p[i], &d[i]);
	}
	
	// Ë³Ê±Õë
	for (long long i = 1; i <= n; i++) s[i] = s[i + n] = p[i] - d[i];
	for (long long i = 1; i <= 2 * n; i++) s[i] += s[i - 1];
	for (long long i = 2 * n; i >= 1; i--) {
		if (hh <= tt && q[hh] > i + n - 1) hh++;
		while (hh <= tt && s[q[tt]] >= s[i]) tt--;
		q[++tt] = i;
		if (i <= n && s[q[hh]] >= s[i - 1]) mark[i] = 1;
	}
	
	// ÄæÊ±Õë
	hh = 0, tt = -1;
	d[0] = d[n];
	for (long long i = 1; i <= n; i++) s[i] = s[i + n] = p[i] - d[i - 1];
	for (long long i = 2 * n; i >= 0; i--) s[i] += s[i + 1];
	for (long long i = 1; i <= 2 * n; i++) {
		if (hh <= tt && q[hh] < i - n + 1) hh++;
		while (hh <= tt && s[q[tt]] >= s[i]) tt--;
		q[++tt] = i;
		if (i > n && s[q[hh]] >= s[i + 1]) mark[i - n] = 1;
	}
	for (long long i = 1; i <= n; i++) {
		if (mark[i]) {
			printf("TAK\n");
		} else {
			printf("NIE\n");
		}
	}
	return 0;
}
