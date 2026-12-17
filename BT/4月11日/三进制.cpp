#include <iostream>
#include <string>
using namespace std;


int n;
string s{""};
int main() {
	cin >> n;
	while (n) {
		s = char(n % 3 + '0') + s;
		n /= 3;
	}
	cout << s << endl;
	return 0;
}
