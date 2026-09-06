#include <iostream>
using namespace std;


int t, n;
int cnt, x, mid;
string s;
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> s;
		cnt = 0;
		for (int i = 0; i < n; i++) {
			if (s[i] == '@') {
				cnt++;
			}
		}
//		printf("cnt @ end\t@cnt:%d\n", cnt);
		if (cnt <= 1) {
			cout << 0 << endl;
			continue;
		}
		x = (cnt + 1) / 2;
		cnt = 0;
		for (int i = 0; i < n; i++) {
			if (s[i] == '@') {
				cnt++;
				if (cnt == x) {
					mid = i;
					break;
				}
			}
		}
//		printf("find mid end\tmid:%d\n", mid);
		cnt = 0;
		x = 0;
		for (int i = mid - 1; i >= 0; i--) {
			if (s[i] == '_') {
				x++;
			} else {
				cnt += x;
			}
		}
//		printf("cnt left end\n");
		x = 0;
		for (int i = mid + 1; i < n; i++) {
			if (s[i] == '_') {
				x++;
			} else {
				cnt += x;
			}
		}
//		printf("cnt right end\n");
		cout << cnt << endl;
	}
	return 0;
}
