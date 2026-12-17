#include <iostream>
using namespace std;


string s;
int n;
int main() {
	cin >> s;
	n = s.size();
	s = " " + s;
	for (int i = 1; i <= n; i++) {
		swap(s[i], s[n - i]);
	}
	for (int i = 1; i <= n; i++) {
		s[i] = 26 - (s[i] - 96) + 97;
	}
	s += 'n';
	for (int i = 1; i <= n; i++) {
		s[i] = (s[i] + 'n' * 'n') % 26 + 97;
	}
	cout << s << endl;
	return 0;
}
