#include <algorithm>
#include <iostream>
#include <string>
using namespace std;


long long t, n, ans;
vector<int> s;
long long a[300005], cnt[300005];
bool cheak(long long x) {
	string s = to_string(x);
	string str = s;
	reverse(s.begin(), s.end());
	return str == s;
}
int main() {
	for (int i = 0; i < (1 << 15); i++) {
		if (cheak(i)) {
			s.push_back(i);
		}
	}
//	freopen("test.in", "R", stdin);
	cin >> t;
	while (t--) {
		for (int i = 1; i < 100005; i++) {
			cnt[i] = 0;
		}
		ans = 0;
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			cnt[a[i]]++;
		}
//		cout << "cnt: ";
//		for (int i = 0; i < 100005; i++) {
//			if(cnt[i]) {
//				printf("%d:%d   ", i, cnt[i]);
//			}
//		}
//		cout << endl;
		for (int i = 1; i <= n; i++) {
			for (int& x : s) {
				int temp = x ^ a[i];
				if (cnt[temp]) {
					ans += cnt[temp];
//					printf("ans = %d\n", ans);
//					printf("##############temp = %d\n", temp);
//					cout << "cnt[ ( x:" << x << " ^ a[i]:" << a[i]
//						 << ") (" << temp << ")]" << " = " << cnt[temp] << endl;
//					cout << a[i] << "^" << temp << endl;
				}
			}
		}
		ans += n; //n个与自己组合的0
		cout << ans / 2 << endl;
	}
	return 0;
}
/*
1
4
13 27 12 26

*/
