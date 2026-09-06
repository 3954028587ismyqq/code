#include <iostream>
using namespace std;


int n;
int a[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cout << -a[i] << " ";
	cout << endl;
	return 0;
}
