#include <iostream>
using namespace std;


int n, r;
int ans[15];
void dfs(int dep, int len) {
	if (dep <= 0) {
		if (len == r) {
			for (int i = 0; i < r; i++) {
				cout << ans[i];
			}
			cout << endl;
		}
		return;
	}
	ans[len] = dep;
	dfs(dep - 1, len + 1);
	dfs(dep - 1, len);
}

int main() {
	cin >> n >> r;
	dfs(n, 0);
	return 0;
}

