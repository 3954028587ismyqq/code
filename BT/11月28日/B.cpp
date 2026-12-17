#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {
	int n;
	cin >> n;
	string s;
	cin >> s;
	stack<char> st;
	int ans = 0;
	for (int i = 0; i < n; i++) {
		if (s[i] == '(') {
			st.push('(');
		} else {
			if (st.empty() || st.top() == ')') {
				st.push('(');
				ans++;
			} else {
				st.pop();
			}
		}
	}
	ans += st.size() / 2;
	cout << ans << endl;
	return 0;
}

