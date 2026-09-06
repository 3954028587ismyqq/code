#include <iostream>
using namespace std;


long long a, b;
char op = ' ';
string s;
int main() {
	cin >> s;
	a = b = 0;
	for (const char& ch : s) {
		if ('0' <= ch && ch <= '9') { // 如果是数字
			b = b * 10 + (ch - '0'); // 累加
		} else {
			if (op == ' ') { // 如果b是第一次读入
				a = b; // 将上一个数字记录
			} else {
				if (op == '+') { // 加法
					a += b;
				} else { // 减法
					a -= b;
				}
			}
			b = 0; // 清空数字
			op = ch; // 记录符号
		}
//		printf("a:%d\tb:%d\top:%c\n", a, b, op);
	}
	cout << a << endl;
	return 0;
}
