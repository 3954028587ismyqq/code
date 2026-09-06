#include <iostream>
using namespace std;


int n, k, maxn, cnt, l, r;
int a[1000005];
int main() {
	cin >> n >> k;
	a[0] = 0;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	maxn = cnt = 0;
	r = k;
	for (int i = l; i <= r; i++) {
		cnt += a[i];
	}
	while(r <= n){
		maxn = max(maxn, cnt);
		cnt -= a[l];
		l++, r++;
		cnt += a[r];
	}
	cout << maxn << endl;
	return 0;
}

