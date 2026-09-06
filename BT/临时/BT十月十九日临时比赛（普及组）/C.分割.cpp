#include <iostream>
#include <algorithm>
using namespace std;


struct p {
	int a;
	int b;
};
int n, ans;
p a[10010];
p sum, cnt;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].a >> a[i].b;
		// 累加总和
		sum.a += a[i].a;
		sum.b += a[i].b;
	}
	sort(a + 1, a + n + 1, [](const p & a, const p & b) {
		return a.a == b.a ? a.b > b.b : a.a < b.a;  // 排序1: 优先价值升序, 其次价格降序
	});
	cnt.a = cnt.b = 0;
	for (int i = 1; i <= n; i++) {
		cnt.a += a[i].a;
		cnt.b += a[i].b;
		if (cnt.b * 2 > sum.b) {
			ans = max(ans, sum.a - cnt.a); // 选右边的
		} else if (cnt.b * 2 == sum.b) {
			ans = max(ans, max(sum.a - cnt.a, cnt.a)); // 任我选
		} else {
			ans = max(ans, cnt.a); // 选左边的
		}
	}
	
	sort(a + 1, a + n + 1, [](const p & a, const p & b) {
		return a.b == b.b ? a.a < b.a : a.b > b.b; // 排序2: 优先价格降序, 其次价值升序
		});
	cnt.a = cnt.b = 0;
	for (int i = 1; i <= n; i++) {
		cnt.a += a[i].a;
		cnt.b += a[i].b;
		if (cnt.b * 2 > sum.b) {
			ans = max(ans, sum.a - cnt.a); // 选右边的
		} else if (cnt.b * 2 == sum.b) {
			ans = max(ans, max(sum.a - cnt.a, cnt.a)); // 任我选
		} else {
			ans = max(ans, cnt.a); // 选左边的
		}
	}
	cout << ans << endl;
	return 0;
}
