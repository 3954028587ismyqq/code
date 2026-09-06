#include <iostream>
#include <algorithm>
using namespace std;


long long a, b, c, d;
void p(long long a, long long b) {
	if (a == b) cout << "=" << endl;
	else if (a < b) cout << "<" <<endl;
	else cout << ">" << endl;
}
int main() {
	cin >> a >> b >> c >> d;
	if (b < 0) a = -a, b = -b;
	if (d < 0) b = -b, d = -d;
	p(a * d, b * c);
	return 0;
}
