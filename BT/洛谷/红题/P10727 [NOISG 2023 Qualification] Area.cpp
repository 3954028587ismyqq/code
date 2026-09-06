#include <iostream>
using namespace std;


int n;
int h, m, maxn;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> h >> m;
		maxn = max(maxn, h * m);
	}
	cout << maxn << endl;
	return 0;
}
