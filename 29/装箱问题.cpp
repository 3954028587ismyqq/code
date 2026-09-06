#include<iostream>
using namespace std;


int v, n, a[200000];
int f(int n, int v) { //ËõĞ¡¹æÄ£
	if (!(n && v))return 0;
	if (v < a[n])return f(n - 1, v);
	return max(f(n - 1, v), f(n - 1, v - a[n]) + a[n]);
}
int main() {
	cin >> v >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	cout << v - f(n, v) << endl;
}
