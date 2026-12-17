#include <iostream>
#include <sstream>
#include <stack>
using namespace std;


string ss;
stack<char> s;
int main() {
	cin >> ss;
	for (char ch : ss) {
		if (ch == '0' || ch == '1' || ch == '?') {
			s.push(ch == '1' ? '1' : '0');
			continue;
		}
		int t1, t2;
		switch (ch) {
			case '|':
				t1 = s.top() - '0', s.pop();
				t2 = s.top() - '0', s.pop();
				s.push((t1 || t2) + '0');
				break;
			case '&':
				t1 = s.top() - '0', s.pop();
				t2 = s.top() - '0', s.pop();
				s.push((t1 && t2) + '0');
				break; 
			case '^':
				t1 = s.top() - '0', s.pop();
				t2 = s.top() - '0', s.pop();
				s.push((t1 ^ t2) + '0');
				break;
		}
	}
	cout << s.top() << endl;
	return 0;
}
