#include <iostream>
using namespace std;


long long L, R;
long long num, cnt;
int main() {
	cin >> L >> R;
	cnt = 0;
	for (int l = 3; l <= 17; l++) {
		for (int d0 = 0; d0 < 10; d0++) {
			string s(l, '0' + d0);
			for (int d1 = 0; d1 < 10; d1++) {
				if (d0 == d1) continue;
//				if (d0 == 2 && l == 3) cout << d1 << endl;
				for (int i = 0; i < l; i++) {
					s[i] = '0' + d1;
//					if (d0 == 2 && l == 3) cout << "\t" << s << endl;
					num = atoll(s.c_str());
					if (s[0] != '0' && L <= num && num <= R) {
//						cout << num << ", ";
						cnt++;
					}
					s[i] = '0' + d0;
				}
			}
		}
	}
//	cout << endl;
	cout << cnt << endl;
	return 0;
}
