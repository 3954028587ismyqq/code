#include <iostream>
using namespace std;


int n;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cout << "**" << string(n - i + 1, ' ') << string(n - i + 1, '*') << endl;
	}
	cout << "***" << endl;
	for (int i = n; i >= 1; i--) {
		cout << "**" << string(n - i + 1, ' ') << string(n - i + 1, '*') << endl;
	}
//	for (int i = 1; i <= n; i++) {
//		cout << "**";
//		for (int j = i; j <= n; j++) cout << ' ';
//		for (int j = i; j <= n; j++) cout << '*';
//		cout << endl;
//	}
//	cout << "***" << endl;
//	for (int i = n; i >= 1; i--) {
//		cout << "**";
//		for (int j = i; j <= n; j++) cout << ' ';
//		for (int j = i; j <= n; j++) cout << '*';
//		cout << endl;
//	}
	return 0;
}
