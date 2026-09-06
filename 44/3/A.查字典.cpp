#include <iostream>
#include <unordered_set>
using namespace std;


int n, m;
string temp;
unordered_set<string> s;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> temp;
		s.insert(temp);
	}
	cin >> m;
	for (int i = 1; i <= m; i++) {
		cin >> temp;
		cout << (s.find(temp) != s.end() ? "Yes" : "No") <<endl;
	}
	return 0;
}
