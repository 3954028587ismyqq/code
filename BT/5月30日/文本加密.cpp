#include <algorithm>
#include <iostream>
#include <cstring>
#include <stdio.h>
using namespace std;


int n;
char c[1005];
int pw[200];
int main() {
	pw[0] = 1;
	for (int i = 1; i <= 128; i++) {
		pw[i] = pw[i - 1] * 2 % 26;
	}
	scanf("%s", &c[1]);
	n = strlen(c + 1) - 1;
	for (int i = 1; i <= n; i++) {
		c[i] = ((c[i] - 97 + pw[c[n + 1]]) % 26 + 26 + 7) % 26 + 97;
	}
	for (int i = 1; i <= n; i++) {
		c[i] = 26 - (c[i] - 96) + 97;
	}
	for (int i = 1; i <= n / 2; i++) {
		swap(c[i], c[n - i + 1]);
	}
	c[n + 1] = '\0';
	puts(c + 1);
	return 0;
}
