#include <iostream>
using namespace std;


int n;
int a[15], ans[15];
void dfs(int dep, int sum) {
	if (dep == n) {
		if (sum == 0) {
			for (int i = 0; i < n; i++) {
				cout << ans[i] << " ";
			}
			cout << endl;
		}
		return ;
	}
	for (int i = -2; i <= 2; i++) {
		ans[dep] = i;
		dfs(dep + 1, sum + a[dep] * i);
	}
}

int main() {
	cin >> n;
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}
	dfs(0, 0);
	return 0;
}

