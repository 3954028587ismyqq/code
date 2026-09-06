#include <iostream>
using namespace std;


int n, m, ans;
int x, y, p, q;
int val[10005];
int in[100005];
int main(void) {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> val[i];
	for (int i = 1; i <= m; i++) {
		cin >> x >> y;
		in[val[x]]++, in[val[y]]--;
	}
	p = q = ans = 0;
	while (p <= 100000) {
		if (in[p] <= 0)
			p++;
		else if (in[q] >= 0)
			q++;
		else {
			ans += abs(p - q);
			in[p]--, in[q]++;
		}
	}
	cout << ans << endl;
	return 0;
}

