#include <iostream>
using namespace std;


char t;
string s;
long long cnt = 0, x = 1;
int main() {
	cin >> s;
	long long n = s.size();
	s = " " + s;
	for (long long i = 1; i <= n; i++) {
		if (s[i] == '.') {
			cout << cnt << '.';
			string a = "";
			long long j;
			for (j = i + 1; j <= n; j++) {
				if (s[j] != '0')break;
			}
			for (; j <= n; j++) {
				a += s[j];
			}
			for (j = a.size() - 1; j >= 0; j--) {
				cout << a[j];
			}
			cout << endl;
			return 0;
		}else if (s[i] == '/') {
			cout << cnt << '/';
			cnt = 0;
			x = 1;
			continue;
		}else if (s[i] == '%') {
			cout << cnt << '%' << endl;
			return 0;
		}
		cnt += (s[i] - '0') * x;
		x *= 10;
	}
	cout << cnt << endl;
	return 0;
}
/*
600.068
*/
