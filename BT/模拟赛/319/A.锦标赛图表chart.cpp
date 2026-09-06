#include <iostream>
#include <stack>
#include <map>
using namespace std;


int x;
string s;
char c, a, b;
stack<char> st;
map<char, int> mp;
int main() {
	cin >> s;
	while (cin >> c >> x) mp[c] = x;
	for (char c : s) {
		if ('a' <= c && c <= 'z') st.push(c);
		if (c == ']') {
			a = st.top();st.pop();
			b = st.top();st.pop();
			if (mp[a] && mp[b]) {
				cout << "No" << endl;
				return 0;
			} else if (!(mp[a] || mp[b])) {
				cout << "No" << endl;
				return 0;
			} else {
				if (mp[a] && mp[a]--) st.push(a);
				if (mp[b] && mp[b]--) st.push(b);
			}
		}
	}
	if (mp[st.top()]) cout << "No" << endl;
	else cout << "Yes" << endl;
	return 0;
}
