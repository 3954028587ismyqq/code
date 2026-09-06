#include <iostream>
#include <algorithm>
using namespace std;


int n, m;
int top, t;
long long sum;
int f[1000010];
int main() { // O(n)
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		sum += t; // 求和
		top = max(top, t); // 最大值
		f[1]++, f[t + 1]--; // 差分
	}
	for (int i = 2; i <= top + 1; i++) f[i] += f[i - 1], f[i - 1] += f[i - 2]; // 一次循环解决两次前缀和
	cout << lower_bound(f + 1, f + top + 1, sum - m) - f << endl; // 懒得写
	return 0;
}
