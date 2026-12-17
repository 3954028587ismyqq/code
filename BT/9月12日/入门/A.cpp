#include <iostream>
using namespace std;


unsigned long long a, b, suma, sumb;
int main() {
	cin >> a >> b;
	while (a) suma += a % 10, a /= 10;
	while (b) sumb += b % 10, b /= 10;
	cout << suma * sumb << endl;
	return 0;
}
