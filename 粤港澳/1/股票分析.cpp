#include <iostream>
using namespace std;


int n, m;
int a_now, a_last;
int dp_now,dp_last;
int main() {
	cin >> n;
	m = 0;
	dp_last = 1;
	cin >> a_last;
	for (int i = 2; i <= n; i++) {
		cin >> a_now;
		if (a_last < a_now) {
			dp_now = dp_last + 1;
		} else {
			dp_now = 1;
		}
		m = max(m, dp_now);
		dp_last = dp_now;
		a_last = a_now;
	}
	cout << m << endl;
	return 0;
}
