#include <bits/stdc++.h>
using namespace std;


long long x, n, cnt = 1;
int main() {
	cin >> x >> n;
	for (long long i = 1; i <= n; i++) {
		cnt += cnt * x;
	}
	cout << cnt << endl;
	return 0;
}
