#include<iostream>
using namespace std;


string S;
int n, tot;
int p[1000010];
char s[1000010];
int main() {
	while (cin >> S) {
		n = S.size();
		s[0] = '$', s[1] = '#', tot = 2;
		for (int i = 0; i < n; i++) { //插入相邻字符之间的#
			s[tot++] = S[i];
			s[tot++] = '#';
		}
		s[tot] = '^';
		int id = 0, mx = 0;
		int ans = 0;
		for (int i = 1; s[i] != '^'; i++) {
			if (i <= mx) {
				p[i] = min(mx - i, p[2 * id - i]);
			} else {
				p[i] = 0;
			}
			while (s[i - p[i]] == s[i + p[i]]) {
				p[i]++;
			}
			p[i]--;
			if (i + p[i] > mx) {
				id = i;
				mx = i + p[i];
			}
			ans = max(ans, p[i]);
		}
		cout << ans << endl;
	}
	return 0;
}
