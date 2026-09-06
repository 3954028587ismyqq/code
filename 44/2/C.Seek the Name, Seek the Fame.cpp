#include <iostream>
#include <cstring>
#include <list>
using namespace std;
using ull = unsigned long long;

const int P = 131;

int n, q;
string str;
ull p[200010];
ull h[200010];
ull ask(const int& l, const int& r) {
	return h[r] - h[l - 1] * p[r - l + 1];
}
int main() {
	while (cin >> str) {
		p[0] = 1;
		n = str.size();
		str = " " + str;
		for (int i = 1; i <= n; i++) {
			p[i] = p[i - 1] * P;
			h[i] = h[i - 1] * P + str[i];
		}
		for (int l = 1; l <= n; l++) {
			int t1, t2;
			t1 = ask(1, l);
			t2 = ask(n - l + 1, n);
			if (t1 == t2) {
				cout << l << " ";
			}
		}
		cout << endl;
	}
	return 0;
}
