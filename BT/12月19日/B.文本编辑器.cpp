#include <iostream>
#include <deque>
using namespace std;

int n = 0;  // 操作数量
char c, d;  // 操作类型，d为插入操作的字符
deque<char> dq;
int x = 0;  // 光标位置，初始在n个字符

int main() {
	cin >> n;  // 读入操作数量
	while (n--) {
		cin >> c;  // 读入操作类型
		if (c == 'i') {  // 插入操作
			cin >> d;  // 读入要插入的字符
			dq.insert(dq.begin() + x, d);  // 在光标位置插入字符
			x++;
		} else if (c == 'd') {  // 删除操作
			if (x < dq.size()) dq.erase(dq.begin() + x);  // 删除光标处的字符
		} else if (c == 'b') {  // 光标左移
			if (x > 0) {  // 如果光标不止在文本开头
				x--;
			}
		} else if (c == 'f') {  // 光标右移
			if (x < dq.size()) {  // 如果光标不超出文本末尾
				x++;
			}
		}
	}
	// 输出最终文本
	for (auto j : dq) {
		putchar(j);
	}
}

