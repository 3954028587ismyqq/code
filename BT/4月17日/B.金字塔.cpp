#include <iostream>
using namespace std;


int n, ans;
int a[200010];
int p[200010];
int q[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) q[i] = min(q[i - 1] + 1, a[i]);
	for (int i = n; i >= 1; i--) p[i] = min(p[i + 1] + 1, a[i]);
	for (int i = 1; i <= n; i++) ans = max(min(p[i], q[i]), ans);
	cout << ans << endl;
	return 0;
}
