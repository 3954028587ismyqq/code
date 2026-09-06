#include <iostream>
using namespace std;


uint64_t k, x;
int main() {
	cin >> k >> x;
	if (x % (k - 1) == 0) cout << x / (k - 1) * k - 1;
	else cout << x / (k - 1) * k + x % (k - 1);
	return 0;
}
