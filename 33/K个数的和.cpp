#include <iostream>
using namespace std;


int n, k, sum, ans;
int a[40], b[40];
void dfs(int dep = 1, int s = 0, int cnt = 0, int top = 1) {
	if (dep - 1 == n) {
		if (s == sum && cnt == k) {
			ans++;
//			for (int i = 1; i < top; i++) {
//				cout << b[i] << " ";
//			}
//			cout << endl;
		}
		return ;
	}
	dfs(dep + 1, s, cnt, top);
	b[top] = a[dep];
	dfs(dep + 1, s + a[dep], cnt + 1, top + 1);
}
int main() {
	// ÊäÈëÊı¾İ
	cin >> n >> k >> sum;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	dfs();
	int s = 1;
	for (int i = 2; i <= k; i++) s *= i;
	cout << ans * s << endl;
	return 0;
}
