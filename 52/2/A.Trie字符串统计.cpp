#include <unordered_map>
#include <iostream>
using namespace std;


int n;
char op, s[100010];
unordered_map<string, int> mp;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	for (int i = 0; i < n; i++) {
		cin >> op >> s;
		if (op == 'I') mp[s]++;
		else printf("%d\n", mp[s]);
	}
	return 0;
}
