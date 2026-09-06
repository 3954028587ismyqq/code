#include <iostream>
#include <algorithm>
using namespace std;


int n, t;
int a[200];
int main() {
	cin >> n;
	for (int i = 1; i <= (1 << n); i++) cin >> a[i];
	t = min(*max_element(a + 1, a + (1 << (n - 1)) + 1), *max_element(a + (1 << (n - 1)) + 1, a + (1 << n) + 1));
	cout << find(a + 1, a + (1 << n) + 1, t) - a << endl;
	return 0;
}
