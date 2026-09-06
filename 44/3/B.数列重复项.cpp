#include <unordered_set>
#include <iostream>
#include <vector>
using namespace std;
using ull = unsigned long long;


ull a, b, c;
ull last, now;
unordered_set<ull> s;
int main() {
	cin >> a >> b >> c;
	last = 1;
	s.insert(last);
	for (int i = 1; i; i++) {
		now = (a * last % c + last % b) % c;
		last = now;
		if (s.find(now) != s.end()) {
			cout << i << endl;
			return 0;
		}
		s.insert(last);
	}
	return 0;
}
