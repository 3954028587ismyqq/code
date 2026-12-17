#include <iostream>
using namespace std;


int n;
string x;
int main() {
	cin >> n;
	while (n--) {
		cin >> x;
		if ((x[x.size() - 1] - '0') % 2) {
			cout << "odd" << endl;
		} else {
			cout << "even" << endl;
		}
	}
	return 0;
}
