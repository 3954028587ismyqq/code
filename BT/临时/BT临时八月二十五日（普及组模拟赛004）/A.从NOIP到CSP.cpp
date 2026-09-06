#include <iostream>
using namespace std;


string s;
bool cheak(int i) {
	bool fn, fo, fi, fp;
	fn = (s[i] == 'n') || (s[i] == 'N');
	fo = (s[i + 1] == 'o') || (s[i + 1] == 'O');
	fi = (s[i + 2] == 'i') || (s[i + 2] == 'I');
	fp = (s[i + 3] == 'p') || (s[i + 3] == 'P');
	return fn && fo && fi && fp;
}
int main() {
//	getline(cin, s);
	cin >> s;
	for (int i = 0; i < s.size();) {
		if (cheak(i)) {
			cout << "CSP";
			i += 4;
		} else {
			cout << s[i];
			i++;
		}
	}
	cout << endl;
	return 0;
}
