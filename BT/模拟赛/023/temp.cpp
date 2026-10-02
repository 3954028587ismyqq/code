#include <iostream>
#include <windows.h>
using namespace std;


int vis[50000000];
int main() {
	freopen("test.in", "w", stdout);
	for (int i = 1; i <= 5e7; i++) {
		printf("%d ", ((int)clock() ^ i * (int)clock()) % 100);
	}
	return 0;
}
