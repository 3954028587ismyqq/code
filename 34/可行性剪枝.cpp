#include <iostream>
using namespace std;
int n, k, sum, ans;
int a[40];


void dfs(int i, int cnt, int s) {
	if (cnt > k || s > sum) return;
	if (i == n) {
		if (cnt == k && s == sum) {
			ans++;
		}
		return;
	}
	dfs(i + 1, cnt, s);
	dfs(i + 1, cnt + 1, s + a[i]);
}
int main() {
	n = 30;
	k = 8;
	sum = 200;
	for (int i = 0; i < 30; i++) {
		a[i] = i + 1;
	}
	ans = 0;
	dfs(0, 0, 0);
	cout << ans << endl;
	return 0;
}
