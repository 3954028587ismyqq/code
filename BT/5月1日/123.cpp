#include <iostream>
#include <windows.h>
using namespace std;


int t;
int a;
int main() {
	cin >> t;
	a = t;
	while (a <= 100) {
		cin >> t;
		a = (a + t % 100) / 2;
		cout << a << endl;
		system("pause");
		system("cls");
	}
	cout << "You win" << endl;
	return 0;
}
