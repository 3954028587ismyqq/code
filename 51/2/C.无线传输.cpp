#include <iostream>
using namespace std;


int n;
char p[1000010];
int fail[1000010];
int main() {
	scanf("%d%s", &n, p + 1);
	int j = 0;
	for (int i = 2; i <= n; ++i) {
		while (j && p[i] != p[j + 1]) j = fail[j];
		if (p[i] == p[j + 1]) ++j;
		fail[i] = j;
	}
	printf("%d", n - fail[n]);
	return 0;
}

