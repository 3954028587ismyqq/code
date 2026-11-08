#include <iostream>
using namespace std;


int i;
bool f;
string s;
int main() {
	while (i++, cin >> s) {
		if (s == "0") break;
		f = 1;
		for (int i = 1; i < s.size(); i++) {
			if (s[i] != s[i - 1]) f = 0;
		}
		if (f && (s[0] == '1' || s[0] == '2' || s[0] == '4' || s[0] == '8')) {
			printf("Case %d: %d\n", i, s.size());
		} else {
			printf("Case %d: %d\n", i, 0);
		}
	}
	return 0;
}
