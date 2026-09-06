#include <iostream>
using namespace std;


int n, k;
bool vis[8000010];
int primer[8000010];
int main() {
	cin >> n;
	for (int i = 2; i <= n; i++) {
		if (!vis[i]) primer[++k] = i;
		for (int j = 1; primer[j] && i <= n / primer[j]; j++) {
			vis[i * primer[j]] = 1;
			if (i % primer[j] == 0) break;
		}
	}
	int cnt = 0;
	for (int i = 2; i + i <= n; i++) {
		if (!vis[i] && !vis[n - i]) cnt++;
	}
	cout << cnt << endl;
	return 0;
}
