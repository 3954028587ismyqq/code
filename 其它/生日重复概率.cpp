#include <iostream>
using namespace std;


double n;
double sum = 1;
int main() {
	cin >> n;
	for (int n = 2; n <= 100; n++) {
		for (double i = 0; i < n; i++) {
			sum *= (365 - i) / 365;
		}
		printf("%f%%\n", (1 - sum) * 100);
	}
	return 0;
}
