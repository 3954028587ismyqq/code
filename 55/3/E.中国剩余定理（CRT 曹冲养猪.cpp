#include <iostream>
using namespace std;

typedef __int128_t int128; 

int n;
int a[15]; 
int b[15]; 
int128 m = 1;

void exgcd(int128 a, int128 b, int128& x, int128& y) {
	if (b == 0) {
		x = 1, y = 0;
		return;
	}
	exgcd(b, a % b, y, x);
	y -= a / b * x;
}

// 专门用于输出 __int128 的函数
void print(int128 x) {
	if (x < 0) {
		putchar('-');
		x = -x;
	}
	if (x > 9) print(x / 10);
	putchar(x % 10 + '0');
}

int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) { // 这里改回正常的 int
		cin >> b[i] >> a[i]; 
		m *= b[i];
	}
	
	int128 res = 0;
	for (int i = 1; i <= n; i++) {
		int128 x, y;
		int128 Mi = m / b[i];
		
		exgcd(Mi, b[i], x, y);
		
		// 确保 x 是正数
		x = (x % b[i] + b[i]) % b[i];
		
		// 计算 term，注意 a[i] 是 int，做乘法前先转换
		int128 term = (int128)a[i] * Mi % m * x % m;
		
		res = (res + term) % m;
	}
	
	// 删掉 if (res == 0) res = m; 直接输出
	print(res);
	cout << endl;
	
	return 0;
}
