#include <iostream>
using namespace std;


int a, b, c, d;
int main() {
	cin >> a >> b >> c >> d;
	if ((a + b) + c == d) {
		cout << "Yes" << endl;
	} else if ((a - b) + c == d) {
		cout << "Yes" << endl;
	} else if ((a * b) + c == d) {
		cout << "Yes" << endl;
	} else if ((a + b) - c == d) {
		cout << "Yes" << endl;
	} else if ((a - b) - c == d) {
		cout << "Yes" << endl;
	} else if ((a * b) - c == d) {
		cout << "Yes" << endl;
	} else if ((a + b)*c == d) {
		cout << "Yes" << endl;
	} else if ((a - b)*c == d) {
		cout << "Yes" << endl;
	} else if ((a * b)*c == d) {
		cout << "Yes" << endl;
	} else {
		cout << "No" << endl;
	}
	return 0;
}
