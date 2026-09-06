#include <iostream>
using namespace std;


int n, x;
string op;
int v[100010];
int main() {
	cin >> n;
	v[0] = 0;
	for (int i = 1; i <= n; i++) {
		cin >> op >> x;
		if (op == "ADD") {
			v[i] = v[i - 1] + x;
		} else if (op == "SUB") {
			v[i] = v[i - 1] - x;
		} else if (op == "SET") {
			v[i] = x;
		} else {
			v[i] = v[i - 1 - x];
		}
	}
	for (int i = 1; i <= n; i++) {
		cout << v[i] << " ";
	}
	cout << endl;
	return 0;
}
