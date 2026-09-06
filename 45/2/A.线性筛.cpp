#include <iostream>
using namespace std;


int n, k;
bool vis[1000000010];
int primer[100000010];
int main() {
	cin >> n;
	for (int i = 2; i <= n; i++) {
		if (!vis[i]) primer[++k] = i;
		for (int j = 1; primer[j] && i <= n / primer[j]; j++) {
			vis[i * primer[j]] = 1;
			if (i % primer[j] == 0) break;
		}
		cout << "\033[2J\033[0;0H" << k << endl;
	}
	for (int i = 1; i <= k; i++) {
		cout << primer[i] << ", ";
	}
	return 0;
}
