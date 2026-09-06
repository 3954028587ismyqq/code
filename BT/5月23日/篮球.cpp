#include <iostream>
using namespace std;


int a, b, c;
int ans, k, s;
string S;
bool p;
int main() {
	cin >> a >> b >> c >> S;
	for (int i = 0; i < S.size(); i++) {
		if (S[i] == 'G') {
			ans += a;
			k++;
			p = 1;
		} else if (S[i] == 'B') {
			ans += a;
			p = 0;
			k++;
			if (k >= 5)s++;
			k = 0;
		} else if (S[i] == 'A') {
			ans += b;
			k += 3;
		} else {
			ans += c;
			k++;
		}
//		cout << endl;
//		printf("i : %d\n", i);
//		printf("\tans = %d\n", ans);
//		printf("\tk = %d\n", k);
//		printf("\ts = %d\n", s);
//		printf("\tp = %s\n", (p ? "true" : "false"));
//		printf("\tS[i] = %c\n", S[i]);
//		cout << endl;
	}
	if (s >= 4) {
		if (!p)cout << ans << endl;
		else cout << ans << endl;
	} else {
		if (p) {
			if (k == 1) {
				s++;
				ans += a + min(b, 3 * c);
				ans += (4 - s) * (2 * a + min(b, 3 * c));
			} else if (k == 2 || k == 3) {
				int need = 3 - (k - 1);
				ans += a + min(b, need * c);
				s++;
				ans += (4 - s) * (2 * a + min(b, 3 * c));
			} else {
				ans += a;
				s++;
				ans += (4 - s) * (2 * a + min(b, 3 * c));
			}
		} else {
			ans += (4 - s) * (2 * a + min(b, 3 * c));
		}
		cout << ans << endl;
	}
	return 0;
}
/*
27 123 58
GBGBGWBGAWAABGWWWBGBGABGW
*/
