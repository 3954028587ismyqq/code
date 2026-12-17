#include <iostream>
using namespace std;


int n, x, m;
int main() {
	cin >> n >> x >> m;
	cout << (x + m - 2) % n + 1 << endl;
	return 0;
}
