#include "Textdb.hpp"
#include <iostream>
using namespace std;


int main() {
	freopen("log.txt", "a", stdout);
	while (1) {
		string s;
		s = GetTextDB("Key_2HrUPqAvmpwoTWWwlvHMMirh");
		if (s.size()) {
			cout << s << endl;
			UpdateTextDB("Key_2HrUPqAvmpwoTWWwlvHMMirh", "");
		}
		Sleep(1000);
	}
	return 0;
}
