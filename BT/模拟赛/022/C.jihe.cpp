#include <unordered_set>
#include <iostream>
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
int m, sum, p, k, t, v;
unordered_set<int> a;
unordered_set<int> b;
int main() {
	m = read();
	while (m--) {
		p = read();
		if (p == 3) k++, sum += a.size();
		else if (p == 4) k--, sum -= a.size();
		else {
			t = read();
			if (p == 2) {
				sum = 0;
				a.swap(b);
			}
			while (t--) {
				v = read();
				if (p == 1) {
					a.insert(v - k);
					sum += v;
				} else {
					if (b.find(v - k) != b.end()) {
						a.insert(v - k);
						sum += v;
					}
				}
			}
		}
		cout << sum << endl;
	}
	return 0;
}
