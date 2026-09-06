#include <iostream>
using namespace std;


string s, t;
int main() {
	while (cin >> t) {
		if (t == "true") {
			s += "1";
		} else if (t == "false") {
			s += "0";
		} else if (t == "and") {
			s += "&";
		} else {
			s += "|";
		}
	}
//	cout << s << endl;
	t = s;
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] == '&') {
			bool a = (s[i - 1] - '0') && (s[i + 1] - '0');
			s = s.substr(0, i - 1) + char(a + '0') + s.substr(i + 2);
			i--;
//			cout << s << endl;
		}
	}
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] == '|') {
			bool a = (s[i - 1] - '0') || (s[i + 1] - '0');
			s = s.substr(0, i - 1) + char(a + '0') + s.substr(i + 2);
			i--;
//			cout << s << endl;
		}
	}
//	cout << s << endl;
	cout << (s == "1" ? "true" : "false") << endl;
	
	s = t;
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] == '|') {
			bool a = (s[i - 1] - '0') || (s[i + 1] - '0');
			s = s.substr(0, i - 1) + char(a + '0') + s.substr(i + 2);
			i--;
		}
	}
	for (size_t i = 0; i < s.size(); i++) {
		if (s[i] == '&') {
			bool a = (s[i - 1] - '0') && (s[i + 1] - '0');
			s = s.substr(0, i - 1) + char(a + '0') + s.substr(i + 2);
			i--;
		}
	}
	cout << (s == "1" ? "true" : "false") << endl;
	return 0;
}
