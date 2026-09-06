#include <algorithm>
#include <iostream>
using namespace std;


int l, r, i;
int main() {
	cin >> l >> r;
	for (i = r; (r / i - (l - 1) / i) < 2; i--);
	cout << i << endl;
	return 0;
}
