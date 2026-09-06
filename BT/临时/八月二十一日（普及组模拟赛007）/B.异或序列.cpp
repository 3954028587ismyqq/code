#include <unordered_map> // 访问，修改，添加都是O(1)
#include <iostream>
using namespace std;


unsigned long long n, x, ans;
unsigned int a[1000010]; // 需要的数字
unordered_map<int, int> t; // 桶，确保最多只有1e6个数
int main() {
	cin >> n >> x; // 输入
	for (int i = 1; i <= n; i++) {
		cin >> a[i]; // 输入原始数据
		t[a[i]]++; // 桶统计
		a[i] ^= x; // 计算需要什么才能使结果为x
	}
	ans = 0; // 累计变量
	for (int i = 1; i <= n; i++) {
		// x保证不为0, 不用特殊处理
		ans += t[a[i]]; // 添加需要的数的数量
	}
	cout << ans << endl; // 输出答案
	return 0;
}
