#include <algorithm>
#include <iostream>
using namespace std;


long long t;
long long n;
long long a[200005];
long long ans = 0;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + n + 1); //排序
	t = a[(n + 1) / 2]; //取中位数
	for (int i = 1; i <= n; i++) { //循环求距离和
		ans += abs(t - a[i]);
	}
	cout << ans << endl;
	return 0;
}
