#include <iostream>
#include <map>
using namespace std;

const int p = 103;

int n, a[200010];
unsigned long long h1[200010];
unsigned long long h2[200010];
unsigned long long pn[200010];
map<unsigned long long, bool> mp;
unsigned long long ans[200010], siz = 0;
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		scanf("%d", &a[i]);
	}
	pn[0] = 1;
	for (int i = 1; i <= n; i++) {
		h1[i] = h1[i - 1] * p + a[i], pn[i] = pn[i - 1] * p;
	}
	for (int i = n; i; i--) {
		h2[i] = h2[i + 1] * p + a[i];
	}
	int tem = 0;
	for (int k = 1; k <= n; k++) {
		int s = 0;
		mp.clear();
		for (int i = 1; i <= n - k + 1; i += k) {
			long long hs1 = h1[i + k - 1] - h1[i - 1] * pn[k], hs2 = h2[i] - h2[i + k] * pn[k];
			hs1 *= hs2;
			if (mp[hs1]) continue;
			mp[hs1] = 1, s++;
		}
		if (s > tem)
			tem = s, ans[siz = 1] = k;
		else if (s == tem)
			ans[++siz] = k;
	}
	printf("%d %d\n", tem, siz);
	for (int i = 1; i <= siz; i++)
		printf("%d ", ans[i]);
	return 0;
}


