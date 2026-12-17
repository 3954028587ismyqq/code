#include <iostream>
using namespace std;


int n, m;
int main() {
	cin >> n;
	m = 0;
	while (m <= 1e10) {
		if ((n & m) && (n | m) && (n ^ m)) {
			cout << m << endl;
			break;
		}
		m++;
	}
	return 0;
}
