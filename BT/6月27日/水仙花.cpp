#include <iostream>
#include <cmath>
using namespace std;


long long n;
double sum = 0;
int main() {
	cin >> n;
	while (n) {
		sum += pow(n % 10, 3);
		n /= 10;
	}
	cout << sum << endl;
	return 0;
}
