#include <iostream>
using namespace std;


int n;
string a, b;
int ch[255];
char tree[30];
void f(int id, int l, int r) {
	tree[id] = a[l];
	if (l >= r) return;
	f(id * 2, l, ch[(int)a[l]] - 1);
	f(id * 2 + 1, ch[(int)a[l]] + 1, r);
}
void print(int i) {
	if (i >= n) return;
	print(i * 2);
	print(i * 2 + 1);
	cout << tree[i];
}
int main() {
	cin >> a >> b;
	n = a.size();
	for (int i = 0; i < n; i++) {
		ch[(int)b[i]] = i;
	}
	f(1, 0, n - 1);
	print(1);
	cout << endl;
	return 0;
}
