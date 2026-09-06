#include <iostream>
#include <algorithm>
using namespace std;


string s;
int n, ans, t;
int a[1000010];
int dis[30] {1000000, -999999, -1};
int main() {
	cin >> s;
	n = s.size();
	s = " " + s;
	a[0] = 0;
	for (int i = 1; i <= n; i++) {
		a[i] = a[i - 1] + dis[s[i] - 'A'];
//		cout << dis[s[i] - 'A'] << " ";
	}
	sort(a, a + n + 1);
//	sort(a + 1, a + n + 1); 前缀和要减a[0]来获取从头出发的，所以不能用这个
//	for (int i = 1; i <= n; i++) {
//		cout << a[i] << " ";
//	}
//	cout << endl;
	ans = t = 0;
	for (int i = 1; i <= n; i++) {
		if (a[i] == a[i - 1]) {
			ans += i - t;
		} else {
			t = i;
		}
	}
	cout << ans << endl;
	return 0;
}

