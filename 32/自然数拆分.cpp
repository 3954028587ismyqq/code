#include <iostream>
using namespace std;


int n;
int a[50];
void dfs(int dep, int len) {
	if (dep <= 0) {
		if (a[1] == n) return;
		for (int i = 1; i < len; i++) {
			cout << a[i] << (i == len - 1 ? "" : "+");
		}
		cout << endl;
		return;
	}
	for (int i = a[len - 1]; i <= dep; i++) {
		a[len] = i;
		dfs(dep - i, len + 1);
	}
}
int main() {
	a[0] = 1;
	cin >> n;
	dfs(n, 1);
	return 0;
}
