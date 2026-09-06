#include <iostream>
using namespace std;


double a, b, c, d;
bool f(double x) {
	return abs(a * x * x * x + b * x * x + c * x + d - 0) <= 1e-7;
}
int main() {
	cin >> a >> b >> c >> d;
	for (double i = -100.00; i <= 100.00; i += 0.01) {
		if (f(i)) {
			printf("%.2f ", i);
		}
	}
	printf("\n");
	return 0;
}
