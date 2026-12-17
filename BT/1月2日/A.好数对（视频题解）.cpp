#include <iostream>
using namespace std;


int n;
long long cnt;
string s[200010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> s[i];
		for (int j = 1; j < i; j++) {
			if (stoll(s[i] + s[j]) % 11 == 0) {
				cnt++;
			}
			if (stoll(s[j] + s[i]) % 11 == 0) {
				cnt++;
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
