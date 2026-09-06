#include <iostream>
#include <algorithm>
using namespace std;


int n;
string ss[25];
bool cmp(string& a, string& b) {
	if (a.size() > b.size()) swap(a, b);
	for (int i = 1; i <= a.size(); i++) {
		if (a[i] != b[i]) {
			return a[i] > b[i];
		}
	}
	return false;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> ss[i];
	}
	sort(ss + 1, ss + n + 1);
	for (int i = 1; i <= n; i++) {
		cout << ss[i];
	}
	cout << endl;
	return 0;
}
