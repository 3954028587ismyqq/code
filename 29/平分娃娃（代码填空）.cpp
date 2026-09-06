#include <cstdio>
#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;

int dp[2][200001], a[10];

int main() {
	freopen("doll.in", "r", stdin);
	freopen("doll.out", "w", stdout);
	int sum = 0;
	for (int i = 1; i <= 6; i++) {
		cin >> a[i];
		sum += a[i] * i;
	}
	if (sum % 2 == 1) {
		cout << "Can't be divided." << endl;
		return 0;
	}
	sum /= 2;
	int flag = 1;
	// 在这里填代码
	
	if (sum == dp[1 - flag][sum]) {
		cout << "Can be divided." << endl;
		return 0;
	}
	cout << "Can't be divided." << endl;
	return 0;
}
