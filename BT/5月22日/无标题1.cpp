#include <iostream>
using namespace std;


string s;
int n, a, b;
int main() {
	cin >> n;
	while (n--) {
		cin >> s;
		for (char c : s) {
			if ('A' <= c && c <= 'Z') a++;
			if ('1' <= c && c <= '9') b++;
		}
		cout << ((s.size() >= 8) && a && b ? 'Y' : 'N') << endl;
	}
	return 0;
}
