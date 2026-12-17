#include <iostream>
using namespace std;


int n;
int l, r;
string a;
long long ans;
int sum[1 << 15];
void dfs(int head, int tail, int depth) {
	if (head == tail) {
		if (l <= depth && depth <= r) {
			if (a[head] == '1') {
				ans += 2;
			} else {
				ans += 5;
			}
		}
		return;
	}
	int mid = (head + tail) >> 1;
	dfs(head, mid, depth + 1);
	dfs(mid + 1, tail, depth + 1);
	if (l <= depth && depth <= r) {
		if (sum[tail] - sum[head - 1] == tail - head + 1) {
			ans += 2;
		} else if (sum[tail] - sum[head - 1] == 0) {
			ans += 5;
		} else {
			ans++;
		}
	}
}
int main() {
	cin >> n;
	cin >> r >> l;
	cin >> a;
	a = " " + a;
	for (int i = 1; i <= (1 << n); i++) {
		sum[i] = sum[i - 1] + (a[i] == '1');
	}
	dfs(1, (1 << n), 0);
	cout << ans << endl;
	return 0;
}
