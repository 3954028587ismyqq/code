#include <iostream>
using namespace std;


int l, r, k;
int l1, x1, y1;
int l2, x2, y2;
bool vis[8000010];
int primer[8000010];
int main() {
	cin >> l >> r;
	for (int i = 2; i <= r; i++) {
		if (!vis[i]) primer[++k] = i;
		for (int j = 1; primer[j] && i <= r / primer[j]; j++) {
			vis[i * primer[j]] = 1;
			if (i % primer[j] == 0) break;
		}
	}
	k = 0;
	for (int i = l; i <= r; i++) {
		if (!vis[i]) {
			primer[++k] = i;
		}
	}
	l1 = 0x3fffffff;
	for (int i = 2; i <= k; i++) {
		if (primer[i] - primer[i - 1] < l1) {
			y1 = primer[i];
			x1 = primer[i - 1];
			l1 = primer[i] - primer[i - 1];
		}
		if (primer[i] - primer[i - 1] > l2) {
			y2 = primer[i];
			x2 = primer[i - 1];
			l2 = primer[i] - primer[i - 1];
		}
	}
	if (l1 == 0x3fffffff) printf("There are no adjacent primes.");
	else printf("%d,%d are closest, %d,%d are most distant.", x1, y1, x2, y2);
	return 0;
}
