#include <iostream>
using namespace std;


int n;
string a;
int sum[1 << 11];
void dfs(int l, int r) {
	if (l == r) {
		cout << (a[l] == '0' ? 'B' : 'I');
		return;
	}
	int mid = (l + r) >> 1;
	dfs(l, mid);
	dfs(mid + 1, r);
	if (sum[r] - sum[l - 1] == r - l + 1) {
		cout << 'I';
	} else if (sum[r] - sum[l - 1] == 0) {
		cout << 'B';
	} else {
		cout << 'F';
	}
}
int main() {
	cin >> n >> a;
	a = " " + a;
	for (int i = 1; i <= (1 << n); i++) {
		sum[i] = sum[i - 1] + (a[i] == '1');
	}
	dfs(1, (1 << n));
	return 0;
}
