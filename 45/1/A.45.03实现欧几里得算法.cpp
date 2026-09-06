#include <iostream>
#include <numeric>
using namespace std;


int n, m;
int main() {
	cin >> n >> m;
	cout << gcd(n, m) << "\n" << lcm(n, m) << endl;
	return 0;
}
