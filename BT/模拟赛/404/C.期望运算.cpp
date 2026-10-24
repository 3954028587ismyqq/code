#include <iostream>
using namespace std;


int n;
int a, ans;
inline char sc() {
	static const int LEN = 1 << 25;
	static char Buf[LEN], *o = Buf, *e = Buf;
	if (o == e) {
		e = (o = Buf) + fread(Buf, 1, LEN, stdin);
		if (o == e) return EOF;
	}
	return *o++;
}
inline void read(int &x) {
	char c;
	int f = 1;
	for (x = 0, c = sc(); (c < '0' || c > '9') && c != '-' && c != EOF; c = sc());
	if (c == '-') f = -1, c = sc();
	for (; c >= '0' && c <= '9'; c = sc()) x = (x << 1) + (x << 3) + (c ^ 48);
	x *= f;
}
inline void write(int x) {
	if (x == 0) {
		putchar('0');
		return;
	}
	if (x < 0) {
		putchar('-');
		x = -x;
	}
	char s[20], *o = s;
	while (x) {
		*o++ = (x % 10) ^ 48;
		x /= 10;
	}
	while (o > s) putchar(*--o);
}
int main() {
	read(n);
	while (n--) {
		read(a);
		ans += a;
	}
	write(ans);
	return 0;
}
