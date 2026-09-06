#include <iostream>
#include <algorithm>
using namespace std;


int a1, a2, a3, a4;
int b1, b2, b3;
int main() {
	cin >> a1 >> a2 >> a3 >> a4;
	cin >> b1 >> b2 >> b3;
	cout << min({a1, a2, a3, a4}) + min({b1, b2, b3}) << endl;
	return 0;
}
