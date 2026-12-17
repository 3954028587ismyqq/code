#include <algorithm>
#include <iostream>
using namespace std;


int main() {
	int n, m;
	cin >> n >> m;
	cout << __gcd(n, m) << " " << (n / __gcd(n, m)*m);
	return 0;
}
