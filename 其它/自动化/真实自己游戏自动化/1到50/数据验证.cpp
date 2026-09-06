#include <iostream>
#include <fstream>
#include <string>
using namespace std;


int n;
string s;
int main() {
	ifstream file("temp.txt");
	printf("\033[?25h");
	for (int i = 1; i <= 50; i++) {
		file >> n >> s;
		cout << "n: " << n << " " << s.size()<< "\n";
		for (int i = 0; i < s.size(); i++) {
			if (s[i] != '#' && s[i] != '\'' && s[i] !='-') {
				cout << (int)s[i] << endl;
				return 0;
			}
			if (i % 27 == 0) {
				cout << endl;
			}
			cout << s[i];
		}
		cout << "\n\n";
		getchar();
		printf("\033[2J\033[0;0H");
	}
	file.close();
	return 0;
}
