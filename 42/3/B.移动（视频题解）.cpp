#include <iostream>
using namespace std;


int n, q;
int l, r;
char ch;
string str;
int a[500010];
int b[500010];
void read(int& num) {
	num = 0;
	char ch = ' ';
	bool flag = false;
	while (ch == ' ' || ch == '\n') {
		ch = getchar();
	}
	if (ch == '-' || ch == '+') {
		flag = (ch == '-' ? true : false);
	} else {
		num = ch - '0';
	}
	ch = getchar();
	while (ch != ' ' && ch != '\n') {
		num = num * 10 + ch - '0';
		ch = getchar();
	}
	if (flag) num = -num;
	return;
}
void read(string& s) {
	s = "";
	char ch = ' ';
	while (ch == ' ' || ch == '\n') {
		ch = getchar();
	}
	ch = getchar();
	while (ch != ' ' && ch != '\n') {
		s += ch;
		ch = getchar();
	}
	return;
}
int main() {
	read(n), read(q), read(str);
	str = " " + str;
	a[n + 1] = -1, b[0] = -1;
	for (int i = 1; i <= n; i++) {
		if (str[n - i + 1] == '#') a[n - i + 1] = n - i + 1;
		else a[n - i + 1] = a[n - i + 2];
		if (str[i] == '#')  b[i] = i;
		else b[i] = b[i - 1];
	}
	while (q--) {
		read(l), read(r);
		if (l > r) swap(l, r);
		if (a[l] == -1 || b[r] == -1) {
			printf("0\n");
		} else {
			printf("%d\n", b[r] - a[l] + 1);
		}
	}
	return 0;
}
