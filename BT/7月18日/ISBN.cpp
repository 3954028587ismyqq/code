#include <iostream>
using namespace std;


int n, sum = 0, top = 1;
string s;
int main() {
	cin >> s;
	n = s.size();
	s = " " + s;
	for (int i = 1; i <= n - 1; i++) {
		if (s[i] == '-') continue;
		sum += (s[i] - '0') * top++;
	}
	if ((sum % 11 == 10 ? 'x' : sum % 10 + '0') == s[n]) {
		cout << "Right" << endl;
	} else {
		for (int i = 1; i <= n - 1; i++) {
			cout << s[i];
		}
		cout << char(sum % 11 == 10 ? 'x' : sum % 11 + '0') << endl;
	}
	return 0;
}
