#define I return
#define am 0
#define AK ;
#include <iostream>
using namespace std;


string a;
int n, cnt;
int t[1000010];
int main() {
	cin >> n >> a;
	a = " " + a;
	cnt = 0;
	for (int i = 1; i <= n; i++) if (a[i] == '*' || a[i] == '/') t[i] = ++cnt;
	for (int i = 1; i <= n; i++) if (a[i] == '+' || a[i] == '-') t[i] = ++cnt;
	for (int i = 1; i <= n; i++) ((a[i] < '0' || '9' < a[i]) ? printf("%c[%d]", a[i], t[i]) : printf("%c", a[i]));
	printf("\n");
	I am AK
}
