#include<iostream>
#include<cstring>
using namespace std;


long long l1, x1, y1;
long long l2, x2, y2;
long long l, r, k, t, cnt;
long long p[1000010];
long long p2[1000010];
bool f[1000010], f2[1000010];
int main() {
	f[1] = true;
	for (int i = 2; i <= 1000000; i++) {
		if (!f[i]) p[++k] = i;
		for (int j = 1; j <= k && p[j] * i <= 1000000; j++) {
			f[p[j] * i] = true;
			if (i % p[j] == 0) break;
		}
	}
	while (cin >> l >> r) {
		cnt = 0;
		memset(f2, false, sizeof(f2));
		for (long long i = 1; i <= k; i++) {
			for (long long j = max(p[i] + p[i], (l + p[i] - 1) / p[i] * p[i]); j <= r; j += p[i]) f2[j - l] = true;
		}
		for (int i = 0; i <= r - l; i++)if (!f2[i])p2[++cnt] = i + l;
		l1 = 100000000, l2 = -1;
		for (int i = 2; i <= cnt; i++) {
			t = p2[i] - p2[i - 1];
			if (t > l2) l2 = t, x2 = p2[i - 1], y2 = p2[i];
			if (t < l1) l1 = t, x1 = p2[i - 1], y1 = p2[i];
		}
		if (cnt < 2) printf("There are no adjacent primes.\n");
		else printf("%lld,%lld are closest, %lld,%lld are most distant.\n", x1, y1, x2, y2);
	}
}


