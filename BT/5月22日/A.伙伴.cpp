#include <iostream>
using namespace std;


int n, m, x;
char l[1000010];
char r[1000010];
int main() {
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++) {
		l[i] = '0' + (i - 1);
		r[i] = '0' + (i + 1);
		if (i == 1) l[i] = '*';
		if (i == n) r[i] = '*';
	}
	while (m--) {
		scanf("%d", &x);
		printf("%c %c\n", l[x], r[x]);
		r[l[x] - '0'] = r[x];
		l[r[x] - '0'] = l[x];
	}
	return 0;
}
