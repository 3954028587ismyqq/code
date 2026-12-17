#include <algorithm>
#include <iostream>
#include <string>
using namespace std;


bool cheak(int n) {
	if (n < 2) {
		return false;
	}
	if (n == 2) {
		return true;
	}
	for (int i = 2; i * i <= n; i++) {
		if (n % i == 0) {
			return false;
		}
	}
	return true;
}
string s;
int abc[26];
int maxn, minn;
int main() {
	cin >> s;
	for (int i = 0; i < s.size(); i++) {
		abc[s[i] - 'a']++;
	}
	maxn = 0;
	minn = 100;
	for (int i  = 0; i < 26; i++) {
		maxn = max(abc[i], maxn);
		if (abc[i] < minn && abc[i] != 0) {
			minn = abc[i];
		}
	}
	if (cheak(maxn - minn)) {
		cout << "Lucky Word" << endl;
		cout << maxn - minn << endl;
	} else {
		cout << "No Answer" << endl;
		cout << 0 << endl;
	}
	return 0;
}
