#include<iostream>
#include<cstdio>
using namespace std;
int n;
double ans = 1.0;
int main() {
	scanf("%d", &n);
	for (int i = 2; i <= n; i++) {
		ans *= (1.0 - 1.0 / (2.0 * i - 1.0));
	}
	cout << ans;
}

