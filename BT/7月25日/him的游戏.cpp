#include <iostream>
using namespace std;


int n, m, a, b;
int main() {
	cin >> n >> m;
	while (n--) {
		cin >> a >> b;
		cout << m + a - b << endl;
	}
	return 0;
}
