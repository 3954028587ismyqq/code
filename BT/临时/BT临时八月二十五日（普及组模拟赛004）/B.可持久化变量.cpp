#include <iostream>
#include <vector>
using namespace std;


int n, x;
string op;
vector<int> v;
int main() {
	cin >> n;
	v.reserve(100010);
	v.push_back(0);
	for (int i = 1; i <= n; i++) {
		cin >> op >> x;
		if (op == "ADD") {
			v.push_back(v[v.size() - 1] + x);
		} else if (op == "SUB") {
			v.push_back(v[v.size() - 1] - x);
		} else if (op == "SET") {
			v.push_back(x);
		} else {
			v.push_back(v[v.size() - 1 - x]);
		}
	}
	for (int i = 1; i <= n; i++) {
		cout << v[i] << " ";
	}
	cout << endl;
	return 0;
}
