#include <iostream>
using namespace std;


int n = 100, k;
bool vis[105];
int primer[105];
int main() {
	for (int i = 2; i <= n; i++) {
		if (!vis[i]) primer[++k] = i;
		for (int j = 1; primer[j] && i <= n / primer[j]; j++) {
			vis[i * primer[j]] = 1;
			if (i % primer[j] == 0) break;
		}
	}
	for (int i = 2; i <= n; i++) {
		if (!vis[i]) cout << i << "\n";
	}
	return 0;
}
