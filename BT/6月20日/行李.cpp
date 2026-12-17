#include <iostream>
using namespace std;


int n, m, k;
int main() {
	cin >> n >> m >> k;
	while (k <= n) {
		cout << k << " ";
		k += m;
	}
	return 0;
}
