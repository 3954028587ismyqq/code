#include <iostream>
using namespace std;


string a, b;
size_t t1, t2;
int main() {
	cin >> a >> b;
	t1 = t2 = 0;
	while (t1 < a.size() || t2 < b.size()) {
		if (t1 < a.size() && t2 < b.size()) {
			if (a[t1] <= b[t2]) {
				cout << a[t1++];
			} else {
				cout << b[t2++];
			}
		} else if (t1 < a.size()) {
			cout << a[t1++];
		} else {
			cout << b[t2++];
		}
	}
	return 0;
}
