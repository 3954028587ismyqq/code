#include <iostream>
using namespace std;


string s;
int main() {
	cin >> s;
	for (char& ch : s) {
		if (ch >= 'a') ch = 'a' + (ch - 'a' + 3) % 26;
		else ch = 'A' + (ch - 'A' + 3) % 26;
	}
	cout << s << endl;
	return 0;
}
