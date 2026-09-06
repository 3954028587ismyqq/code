#include <Windows.h>
#include <iostream>
#include "keyou.hpp"
using namespace std;


int main() {
	init();
	
	addbind({WM_LBUTTONUP, NULL_EVENT}, [](LPARAM lParam)->bool{
		
		return 1;
	});
	while (1) {
		Sleep(1000000);
	}
	return 0;
}
