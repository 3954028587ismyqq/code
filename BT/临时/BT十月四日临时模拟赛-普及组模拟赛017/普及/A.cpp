#include <iostream>
using namespace std;


long long x, h, y;
int main() { // O(h) = O(1000)
	cin >> x >> h >> y; // 输入数据
	for (long long i = 0; i < h; i++) { // 从现在(0)到过期前(h - 1)
		x -= (i + 9) / 10; // 降价
		if (y >= x) { // 可以购买
			cout << i << endl; // 输出
			return 0; // 结束 
		}
	}
	cout << "IMPOSSIBLE" << endl; // 到烂了也买不起
	return 0;
}
