#include <iostream>
using namespace std;


int n;
int k;
bool vis[8000010];
int primer[8000010];
int main() {
	for (int i = 2; i <= 1e6; i++) {
		if (!vis[i]) primer[++k] = i;
		for (int j = 1; primer[j] && i <= 1e6 / primer[j]; j++) {
			vis[i * primer[j]] = 1;
			if (i % primer[j] == 0) break;
		}
	}
	while (cin >> n) {
		if (n == 0) break;
		bool flag = 0;
		for (int i = 2; i + i <= n; i++) {
			if ((!vis[i]) && (!vis[n - i])) {
				printf("%d = %d + %d\n", n, i, n - i);
				flag = 1;
				break;
			}
		}
		if (!flag) {
			printf("Goldbach's conjecture is wrong.\n");
		}
	}
	return 0;
}
