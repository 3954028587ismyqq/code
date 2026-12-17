#include <algorithm>
#include <iostream>
#include <string>
using namespace std;


int tlen, ans;
int t, n;
string s, lastStr, temp;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> n >> s;
		lastStr = "";
		ans = n;
		for (int i = 0; i < s.size(); i++) {
			if (lastStr.size() == 1 && lastStr[0] == s[i]) {
				ans--;
				i++;
				lastStr = s[i-1] + s[i];
			} else {
				lastStr = s[i];
			}
//			cout << lastStr << " ";
		}
//		cout << endl;
		cout << ans << endl;
	}
	return 0;
}
