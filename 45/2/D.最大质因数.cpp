#include <iostream>
#include <cmath>
using namespace std;


int n, k;
int last[1000010];
bool vis[1000010];
int uuid[1000010];
int primer[1000010];
int main() {
	for (int i = 2; i <= 1e6; i++) {
		if (!vis[i]) {
			primer[++k] = i;
			uuid[i] = k;
			last[i] = i;
		}
		for (int j = 1; primer[j] && i <= 1e6 / primer[j]; j++) {
			vis[i * primer[j]] = 1;
			last[i * primer[j]] = i;
			if (i % primer[j] == 0) break;
		}
	}
	while (cin >> n) {
		if (n == 1) {
			cout << "0\n";
			continue;
		}
		cout << uuid[last[n]] << "\n";
	}
	return 0;
}
