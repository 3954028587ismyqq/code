#include <iostream>
using namespace std;


string s;
int main() {
	cin >> s;
	if (s[0] == '0') cout << s << endl;
	else if (s[0] == '1') {
		cout << s[0];
		for (int i = 1; i < s.size(); i++) {
			cout << (s[i] == '0' ? '1' : '0');
		}
		cout << endl;
	} else while (true);
	return 0;
}
