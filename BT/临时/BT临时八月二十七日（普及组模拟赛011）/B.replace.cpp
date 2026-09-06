#include <unordered_map>
#include <functional>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;


int n, l, top;
string s, c;
int main() {
	cin >> n >> s >> c;
	l = s.size();
	sort(c, c.end());
	top = 0;
	for (int i = 0; i <= n - 1; i++) {
		while (top <= l - 1 && s[top] >= c[i]) top++;
		if (top <= l - 1) {
			s[top] = c[top];
		} else break;
	}
	cout << s << endl;
	return 0;
}
