#include <iostream>
#include <numeric>
using namespace std;


int t, n, a, b;
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> a >> b;
		if (n / gcd(a, b) % 2 == 0) {
			printf("mm\n");
		} else {
			printf("gg\n");
		}
	}
	return 0;
}
