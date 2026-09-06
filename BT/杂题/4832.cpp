#include <iostream>
using namespace std;


int v[31];
string s;
int maxn = -1;
int in = -1;
int main() {
	cin >> s;
	for (int i = 0; i < s.size(); i++) {
		v[s[i] - 'a']++;
	}
	for (int i = 0; i < 26; i++) {
		if (v[i] > maxn) {
			in = i;
			maxn = v[i];
		}
	}
	cout << char(in + 'a') << endl;
	return 0;
}
