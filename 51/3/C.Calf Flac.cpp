#include <bits/stdc++.h>
using namespace std;


char a[40010];
int b[40010];
int f[40010];
int f_[40010];
int res[40010];
int main() {
	int p = 0;
	while ((a[p] = getchar()) != EOF)p++;
	a[p] = 0;
	int len = strlen(a), j = 1;
	memset(b, 0x25, sizeof(b));
	for (int i = 0; i < len; i++) {
		if (isalpha(a[i])) {
			f[i] = j;
			f_[j] = i;
			b[j] = a[i];
			if (islower(b[j]))
				b[j] -= 32;
			j += 2;
		}
	}
	//从[0,j)跑马拉车
	int more = 0, pos = 0;
	for (int i = 0; i < j; i++) {
		if (more > i)
			res[i] = min(res[2 * pos - i], more - i);
		else
			res[i] = 1;
		while (i + res[i] < j && i - res[i] >= 0 && b[i + res[i]] == b[i - res[i]])
			res[i]++;
		if (i + res[i] - 1 > more) {
			more = i + res[i] - 1;
			pos = i;
		}
	}
	int maxLengthPos = 0;
	for (int i = 1; i < j; i++)
		if (res[i] > res[maxLengthPos])
			maxLengthPos = i;
	int r = maxLengthPos + res[maxLengthPos] - 2, l = maxLengthPos - res[maxLengthPos] + 2;
	int L = f_[l], R = f_[r];
	printf("%d\n", 1 + (r - l) / 2);
	for (int i = L; i <= R; i++)
		printf("%c", a[i]);
	return 0;
}

