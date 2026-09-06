#include <windows.h>
#include <iostream>
#include "say.hpp"
using namespace std;


string s;
int main() {
loop:
	cin >> s;
	say(s);
	goto loop;
	return 0;
}
