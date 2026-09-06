#include <unordered_map>
#include <iostream>
using namespace std;


int n;
unordered_map<int, string> mp;
string f(int x) {
	if (x == 1) return "2(0)";
	else if (x == 2) return "2";
	if (!mp[x].empty()) return mp[x];
	int k = 1 << 15;
	string s = "";
	while (x) {
		while (k > x) k >>= 1;
		s += "2(" + f(k) + ")+";
		x -= k;
	}
	return s.substr(0, s.size() - 1);
}
int main() {
	cin >> n;
	cout << f(n) << endl;
	return 0;
}
