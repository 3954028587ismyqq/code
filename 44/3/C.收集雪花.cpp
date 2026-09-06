#include <unordered_map>
#include <unordered_set>
#include <iostream>
using namespace std;


int f[1000010];
int n, t, ans, last;
unordered_map<int, int> mp;
int main() {
	cin >> n;
	last = 1;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		f[i] = max(f[i - 1], mp[t]);
		ans = max(ans, i - f[i]);
		mp[t] = i;
	}
	cout << ans << endl;
	return 0;
}
/*
36
135 167 116 133 57 102 136 16 60 130
90 94 129 61 79 150 126 116 41 142
125 156 40 68 81 25 122 143 60 75
110 193 174 20 138 137
*/
