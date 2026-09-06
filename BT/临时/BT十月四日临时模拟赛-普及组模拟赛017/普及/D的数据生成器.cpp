#include <iostream>
#include <random>
using namespace std;


int n = 100, m = 100, x, k;
random_device g;
uniform_int_distribution<> r(1, 1000000);
int main() {
	x = uniform_int_distribution<>(1, 100)(g);
	k = uniform_int_distribution<>(1, n - x)(g);
	printf("%d %d %d %d\n", n, m, x, k);
	while (n --> 0) cout << r(g) << " ";
	cout << endl;
	while (m --> 0) cout << r(g) << " ";
	cout << endl;
	return 0;
}
