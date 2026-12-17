#include <algorithm>
#include <iostream>
using namespace std;


string s;
string a, b;
int n, p1, p2;
int main() {
	cin >> s;
	n = s.size();
	p1 = s.find('.');
	p2 = s.find('/');
	if (p1 < s.size()) {
		a = s.substr(0, p1);
		b = s.substr(p1 + 1);
		reverse(a.begin(), a.end());
		reverse(b.begin(), b.end());
		cout << stoi(a) << "." << b << endl;
	} else if (p2 < s.size()) {
		a = s.substr(0, p2);
		b = s.substr(p2 + 1);
		reverse(a.begin(), a.end());
		reverse(b.begin(), b.end());
		cout << stoi(a) << "/" << stoi(b) << endl;
	} else if (s[n - 1] == '%') {
		a = s.substr(0, n - 1);
		reverse(a.begin(), a.end());
		cout << stoi(a) <<  "%" << endl;
	} else {
		a = s.substr(0, n);
		reverse(a.begin(), a.end());
		cout << stoi(a) << endl;
	}
	return 0;
}
