#include <iostream>
#include <unordered_map>
using namespace std;


int n;
string s;
int maxcnt;
unordered_map<char, int> mp;
int main() {
	scanf("%d", &n);
	while (n--) {
		maxcnt = 0;
		mp.clear();
		scanf("%c", s.c_str());
		for (char ch : s) {
			mp[ch]++;
			maxcnt = max(maxcnt, mp[ch]);
		}
		if (maxcnt * 2 > s.size()) {
			printf("%d\n", maxcnt * 2 - s.size());
		} else {
			printf("%d\n", s.size() % 2);
		}
	}
	return 0;
}
