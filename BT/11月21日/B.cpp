#include <iostream>
#include <algorithm>
using namespace std;


int n, k;
long long ans;
long long a[1000010];
long long sum[1000010];
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = n; i >= 1; i--) sum[i] = sum[i + 1] + a[i];
	ans += sum[1];
	sort(sum + 2, sum + n + 1, greater<long long>());
	for (int i = 2; i <= k; i++) ans += sum[i];
	cout << ans << endl;
	return 0;
}
