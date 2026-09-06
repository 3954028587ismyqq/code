#include <iostream>
using namespace std;


int n, sum = 0, top = 1;
string s;
int main() {
	cin >> s;
	for (int i = 0; i < s.size(); i++) s[i] -= '0';
	sum = s[0] + s[2]*2+s[3]*3+s[4]*4 + s[6]*5+s[7]*6+s[8]*7+s[9]*8+s[10]*9;
	if ((sum % 11 == 10 ? 'x' : sum % 10 + '0') == s[n]) {
		cout << "Right" << endl;
	} else {
		for (int i = 0; i < s.size() - 1; i++) {
			cout << char(s[i] + '0');
		}
		cout << char(sum % 11 == 10 ? 'x' : sum % 11 + '0') << endl;
	}
	return 0;
}
