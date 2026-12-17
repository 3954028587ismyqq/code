#include <iostream>
#include <cstring>
using namespace std;


int len;
string s;
int f[150][150];
bool match(int l, int r) {
	return (s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']');
}
int main() {
	while (cin >> s) {
		if (s == "end") break;
		memset(f, 0, sizeof(f));
		len = s.size();
		for (int p = 1; p < len; p++) {
			for (int i = p; i < len; i++) {
				int j = i - p;
				if (match(j, i)) {
					f[j][i] = f[j + 1][i - 1] + 2;
				}
				for (int k = j; k < i; k++) {
					f[j][i] = max(f[j][i], f[j][k] + f[k + 1][i]);
				}
			}
		}
		cout << f[0][len - 1] << endl;
	}
	return 0;
}
