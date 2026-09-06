#include <iostream>
using namespace std;


string s;
int n, x, y;
int c[50010];
int lowbit(int x) {
	return x&(-x);
}
int getsum(int x) {
	int sum = 0;
	while (x) {
		sum += c[x];
		x -= lowbit(x);
	}
	return sum;
}
void update(int x, int v) {
	while (x <= n) {
		c[x] += v;
		x += lowbit(x);
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> x;
		update(i, x);
	}
	while (cin >> s && s != "End") {
		cin >> x >> y;
		if (s == "Query") cout << getsum(y) - getsum(x - 1) << endl;
		else if (s == "Add") update(x, y);
		else if (s == "Sub") update(x, -y);
	}
	return 0;
}
