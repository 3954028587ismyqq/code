#include <iostream>
#include <algorithm>
using namespace std;


int n;
long long ans;
unsigned long long sum;
struct p {
	int w, s;
	bool operator<(p o) {
		return (w == o.w ? s < o.s : w < o.w);
	}
};
p a[300010];
int main() { // O(n log n)
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i].w >> a[i].s;
	sort(a + 1, a + n + 1);
	sum = 0;
	ans = INT64_MIN;
	for (int i = 1; i <= n; i++) {
		if (i != n && a[i].s > a[i + 1].s && (a[i].s - a[i + 1].s) > (a[i + 1].w - a[i].w)) swap(a[i], a[i + 1]);
		sum += a[i - 1].w;
		ans = max(ans, (long long)sum - a[i].s);
	}
	cout << ans << endl;
	return 0;
}

/*
2 1
1 3
3 2
*/
