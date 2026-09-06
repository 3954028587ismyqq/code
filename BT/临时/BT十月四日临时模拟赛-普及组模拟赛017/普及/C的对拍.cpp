#include <iostream>
using namespace std;


int n, ans;
int a[200010];
int b[200010];
int c[200010];
void dfs(int i, int j) {
//	cout << i << " " << j << endl;
	int top = 1;
	for (int k = 1; k <= n; k++) {
		if (b[k] == c[top]) {
			top++;
		}
	}
	if (top - 1 == j) ans = max(ans, j);
//	for (int i = 1; i <= j; i++) cout << c[i] << " ";
//	cout << endl;
	if (i >= n) {
//		printf("return");
		return;
	}
	for (int k = i + 1; k <= n; k++) {
//		cout << "k:" << k << endl;
		if (j == 0 || a[k] == c[j] + 1) {
			c[j + 1] = a[k];
			dfs(k, j + 1);
		}
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cin >> b[i];
	dfs(0, 0);
	cout << ans << endl;
	return 0;
}
