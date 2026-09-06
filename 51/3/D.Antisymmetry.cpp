#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;


int a[1000005];
int s[2000005];
long long ans[2000005];
void manacher(int a[], int n) {
	s[0] = 2;
	for (int i = 0; i < n; ++i) {
		s[i * 2 + 1] = a[i];
		s[i * 2 + 2] = 3;
	}
	s[2 * n] = 4;
	int maxr = 0, mid;
	for (int i = 1; i < n * 2; ++i) {
		if (i > maxr)ans[i] = 1;
		else ans[i] = min(ans[mid * 2 - i], maxr - i + 1LL);
		while (s[i + ans[i]] == s[i - ans[i]])++ans[i];
		if (i + ans[i] - 1 > maxr) {
			mid = i;
			maxr = mid + ans[i] - 1;
		}
	}
}
int n;
int main() {
	scanf("%d\n", &n);
	for (int i = 0; i < n; ++i) {
		a[i] = getchar() - 48;
	}
	for (int i = 1; i < n; i += 2) a[i] ^= 1;
	manacher(a, n);
	long long res = 0;
	for (int i = 2; i < n * 2; i += 2) res += ans[i] / 2;
	printf("%lld", res);
}

