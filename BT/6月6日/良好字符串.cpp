#include <iostream>
using namespace std;


int n;
string s;
int cnt[30], cnt_[105];
int main() {
	cin >> s;
	n = s.size();
	s = " " + s;
	for (int i = 1; i <= n; i++) {
		cnt[s[i] - 'a' + 1]++;
	}
	for (int i = 1; i <= 26; i++) {
		cnt_[cnt[i]]++;
	}
	//
//	cout << "cnt:" << endl;
//	for (int i = 1; i <= 26; i++) {
//		cout  << "\t" << char('a' + i - 1) << "\t" << cnt[i] << endl;
//	}
//	cout << endl;
//	cout << "cnt_:" << endl;
//	for (int i = 1; i <= n; i++) {
//		cout << "\t" << i << "\t" << cnt_[i] << endl;
//	}
//	cout << endl;
	//
	for (int i = 1; i <= n; i++) {
		if (cnt_[i] != 0 && cnt_[i] != 2) {
			cout << "No" << endl;
			return 0;
		}
	}
	cout << "Yes" << endl;
	return 0;
}
