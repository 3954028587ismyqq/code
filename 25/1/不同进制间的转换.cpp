#include <iostream>
#include <string>
#include <stdio.h>
using namespace std;


int digit[105];
string s;
int main() {
	int a, b;
	cin >> s >> a >> b;
	int cnt_10 = 0;
	for (int i = s.size() - 1, now = 1; i >= 0; i--, now *= a) {
		int t = s[i] - '0';
		cnt_10 += t * now;
//		printf("(%c/%d,%d : %d) ", s[i], t, now, cnt_10);
	}
//	printf("\n");
//	cout << cnt_10 << endl << endl;
	int len = 0;
	while (cnt_10) {
		digit[len++] = cnt_10 % b;
		cnt_10 /= b;
	}
	while (len--) {
		cout << digit[len];
	}
	cout << endl;
	return 0;
}
