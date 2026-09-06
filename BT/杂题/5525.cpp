#include <iostream>
using namespace std;


string s;
int x, y;
int main() {
	x = y = 0;
	cin >> s;
	for (char ch : s) {
		if (ch < 'a') x++;
		else y++;
	}
	cout << min(x, y) << endl;
	return 0;
}
