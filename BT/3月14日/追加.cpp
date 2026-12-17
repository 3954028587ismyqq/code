#include <iostream>
#include <vector>
using namespace std;


int n;
vector<int> v;
int op;
int t;
int main() {
	cin >> n;
	while (n--) {
		cin >> op >> t;
		if (op == 1) {
			v.push_back(t);
		} else if (op == 2) {
			cout << v[v.size() - t] << endl;
		}
	}
	return 0;
}
