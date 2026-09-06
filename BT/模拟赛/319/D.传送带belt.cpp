#include <iostream>
using namespace std;


int n, m, sum;
int a, b, c, d;
int main() {
	cin >> n >> m;
	while (m--) {
		cin >> a >> b >> c >> d;
		sum += (b - a) + (c - 1);
		if (d) cout << sum << endl;
	}
	return 0;
}
