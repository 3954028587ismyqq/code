#include <iostream>
using namespace std;


int a[300010];
struct p {
	int a, b, c;
} s[300010];
int n, sum = 0, mid, m;
bool f(int to, int from, int val) { // to向from主动要val张牌
	if (a[from] >= val) { // 可以直接给
		a[from] -= val;
		a[to] += val;
		s[++m] = {from, to, val};
		return true; // 乞讨成功
	}
	if (from == 1) return false; // 乞讨失败
	if (from == n) return false;
	if (f(from, from + (from - to), val + (mid - a[from]))) {
		a[from] -= val;
		a[to] += val;
		s[++m] = {from, to, val};
		return true; // 乞讨成功
	} else {
		return false; // 乞讨失败
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
	}
	mid = sum / n;
	for (int i = 1; i <= n; i++) {
		if (a[i] < mid) { // 不够就去乞讨
			if (i == 1) { // 只能向右
				f(1, 2, mid - a[i]);
			} else if (i == n) { // 只能向左
				f(n, n - 1, mid - a[i]);
			} else {
				if (!f(i, i - 1, mid - a[i])) { // 优先向左乞讨(字典序更小)
					f(i, i + 1, mid - a[i]); // 失败
				}
			}
		}
	}
	cout << m << endl;
	for (int i = 1; i <= m; i++) {
		cout << s[i].a << " " << s[i].b << " " << s[i].c << endl;
	}
	return 0;
}
