#include <iostream>
using namespace std;


int n;
string s, f[105];
bool cheak(string a, string b) {
	long long c, d;
	for (int i = 0; i < (int)a.size(); i++) c = c * 10 + a[i] - '0';
	for (int i = 0; i < (int)b.size(); i++) d = d * 10 + b[i] - '0';
	return c > d;
}
void p(int x) {
	if (x <= 0) return;
	p(x - f[x].size());
	cout << f[x] << (x == n ? "" : ",");
}
int main() {
	cin >> s;
	n = s.size();
	s = "0" + s;
	f[0] = s[0];
	f[1] = s[1];
	for (int i = 2; i <= n; i++) {
		for (int j = i - 1; j >= 0; j--) {
			string cs = s.substr(j + 1, i - j);
			if (cheak(cs, f[j])) {
				f[i] = cs;
				break;
			}
		}
	}
	p(n);
	return 0;
}
