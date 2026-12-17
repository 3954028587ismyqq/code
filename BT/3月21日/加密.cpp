#include <iostream>
using namespace std;


int n;
int abc[26];
int main() {
	cin >> n;
	for (int i = 0; i < 26; i++) {
		abc[i] = (i + n) % 26;
	}
	for (int i = 0; i < 26; i++) {
		cout << char('A' + abc[i]);
	}
	cout << endl;
}
