#include <iostream>
using namespace std;


int n, sum = 0, ans;
int a[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
	}
	for (int i = 1; i <= n; i++) {
		ans = sum;
		for (int j = 1; j <= n; j++) {
			if (i == j) ans -= a[i];
			else ans -= min(a[j], n - abs(j - i));
		}
		cout << ans << endl;
	}
	return 0;
}
/*
1	2	3	4	5
10	1	10	10	10 
0	0	8

*/
