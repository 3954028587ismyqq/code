#include <iostream>
using namespace std;


int t;
int j, ans;
string a, b;
int main() {
	cin >> t;
	for (int i = 1; i <= t; i++) {
		cin >> a >> b;
		j = ans = 0;
		for (const char& c : b) {
//			printf("%c %c\n", a[j], c);
			while (j < a.size() && a[j] != c) {
				j++;
				ans++;
//				printf("\033[31m%d:%c\t%c\033[0m\n", j, a[j], c);
			}
			j++;
			if (j >= a.size()) break;
		}
		cout << ans << endl;
	}
	return 0;
}
