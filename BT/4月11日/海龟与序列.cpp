#include <iostream>
using namespace std;


int m, a, b, f = 1;
int main() {
	cin >> m >> a;
	for (int i = 0; i < m - 1; i++) {
		cin >> b;
		if (a != b) {
			f = 0;
		}
	}
	cout << (f ? 0 : m - 1) << endl;
	return 0;
}
