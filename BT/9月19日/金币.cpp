#include <iostream>
using namespace std;


int t, n;
bool end;
int a[1010];
int main() {
	cin >> t;
	while (t-- && cin >> n) {
		for (int x, y, i = 1; i <= n; i++) {
			cin >> x >> y;
			if (a[y] && a[y] != x) {
				end = true;
			}
			a[y] = x;
		}
	}
	return 0;
}
