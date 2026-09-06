#include <iostream>
using namespace std;


int t, k;
int n, top;
int f[2030];
bool cheak(int x) { // 判断是否优美:O(k), k不超过4
	if (x % 7 == 0) return true; // 如果是7的倍数
	while (x) { // 如果x还没看完
		if (x % 10 == 7) return true; // 判断个位是否为7
		x /= 10; // 下一位
	}
	return false; // 都不是
}
int main() { // O(n*k) = O(n)
	n = 7; // 第一个数一定是7
	top = 0; // top从0开始
	cin >> t; // 输入t
	while (t--) { // t次询问
		cin >> k; // 输入k
		while (top < k) { // 算到包含k
			if (cheak(n)) { // 如果满足条件
				f[++top] = n; // 保存数据：确保每个数只算一次
			}
			n++; // 向上枚举
		}
		cout << f[k] << endl; // 输出记录
	}
	return 0;
}
