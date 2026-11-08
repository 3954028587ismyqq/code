#include <bits/stdc++.h>
using namespace std;


int n, ans;
bool b[30];
string s1, s2;
int main() {
	cin >> n;
	while (n--) {
		cin >> s1 >> s2;
		int len = s1.size();
		memset(b, 0, sizeof(b));
		for (int i = 0; i < len; i++) b[s1[i] - 'A'] = 1;
		len = s2.size();
		bool x = 1;
		for (int i = 0; i < len; i++)
			if (!b[s2[i] - 'A']) x = 0;
		if (x) {
			if (s1.size() == s2.size()) ans += 10;
			else ans += 5;
		}
	}
	cout << ans;
	return 0;
}
