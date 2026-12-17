#include <iostream>
using namespace std;


int n;
string s;
int main() {
	cin >> n >> s;
	for (int i = 0; i < n; i++) {
		if (s[i] != 'z') {
			for (int j = 0; j < n; j++) {
				if (j < i) cout << s[j];
				else if (s[j] > s[i]) {
					for (int i = j; i < n; i++) {
						cout << s[i];
					}
					break;
				} else cout << char(s[j] + ('z' - s[i]));
			}
			return 0;
		}
	}
	cout << s;
	return 0;
}
