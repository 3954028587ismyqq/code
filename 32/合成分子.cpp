#include <iostream>
using namespace std;


int a[15], ans = 0;
void dfs(int u, int sum, int op) {
	if (u == 10) {
		if (sum == 0) {
			if (op) {
				for (int i = 1; i <= u; i++) {
					cout << a[i] << " ";
				}
				cout << endl;
			}
			ans++;
//			printf("ans : %d\n", ans);
		}
		return;
	}
	if (sum <= 0) return;
	for (int i = 1; i <= 3; i++) {
		a[u + 1] = i;
		dfs(u + 1, sum - i, op);
	}
}
int main() {
	int n;
	cin >> n;
	dfs(0, n, 0);
	cout << ans << endl;
	dfs(0, n, 1);
	return 0;
}
