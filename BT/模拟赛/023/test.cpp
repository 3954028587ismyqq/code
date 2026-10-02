#include <algorithm>
#include <iostream>
#include <vector>
#include <Sort>
using namespace std;


char xch, xB[1 << 15], *xS = xB, *xTT = xB;
#define getc() (xS==xTT&&(xTT=(xS=xB)+fread(xB,1,1<<15,stdin),xS==xTT)?0:*xS++)
inline int read() {
	int x = 0, f = 1;
	char ch = getc();
	while (ch < '0' || ch > '9') {
		if (ch == '-')f = -1;
		ch = getc();
	}
	while (ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getc();
	}
	return x * f;
}
int n;
vector<int> v;
int main() {
	freopen("test.in", "r", stdin);
	v.resize(5e7);
	for (int& a : v) {
		a = read();
	}
	sort(v.begin(), v.end());
//	alg::sort(v, 100);
	return 0;
}
