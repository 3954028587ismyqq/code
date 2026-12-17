#include <algorithm>
#include <iostream>
using namespace std;


const int N = 1e6 + 10;
long long t, n, m;
long long sum1[N], sum2[N], ans;
struct node {
	long long a;
	long long b;
} interval[N];
bool cmp(node x1, node x2) {
	return x1.a - x1.b > x2.a - x2.b;
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) cin >> interval[i].a >> interval[i].b;
		sort(interval + 1, interval + n + 1, cmp);
		for (int i = 1; i <= n; i++) {
			sum1[i] = sum1[i - 1] + interval[i].a;
			sum2[i] = sum2[i - 1] + interval[i].b;
		}
		2 * n - 1 <= m ? ans = sum2[n] : ans = 0;
		for (int x = 2; x <= n; x++) {
			if (2 * n - x <= m) {
				ans = max(sum1[x] + sum2[n] - sum2[x], ans);
			}
		}
		cout << ans << endl;
	}
}

