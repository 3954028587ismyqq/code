#include <iostream>
using namespace std;


long long n, len;
string s;
int main() {
	cin >> s >> n;
	len = s.size();
	long long b = len;
	while (b < n) b *= 2;
	while (n > len) {
		b /= 2;
		if (n > b) {
			n = n - b - 1;
			if (n == 0) {
				n = b;
			}
		}
	}
	cout << s[n - 1] << endl;
	return 0;
}
