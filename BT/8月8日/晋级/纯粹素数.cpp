#include <iostream>
using namespace std;


int n, top = 0;
bool flag[1000010];
bool f[1000010];
int prime[1000010];
inline int get(int x) { // O(1): 最多为6,可以忽略
	string s = to_string(x);
	int sum = 0;
	for (int i = 1; i < (int)s.size(); i++) { // 去掉首位
		sum = sum * 10 + (s[i] - '0');
	}
	return sum;
}
int main() {
	cin >> n;
	for (int i = 2; i <= n; ++i) { // 筛选素数 O(n)
		if (!flag[i]) {
			prime[++top] = i;
		}
		for (int j = 1; j <= top; ++j) { 
			if (i * prime[j] > n)  break;
			flag[i * prime[j]] = 1;
			if (i % prime[j] == 0)  break;
		}
	}
	f[0] = 1;
//	int cnt = 0;
	for (int i = 1; i <= top; i++) { // O(1)
		if (f[get(prime[i])]) { // 类似动态规划
			cout << prime[i] << " ";
//			cnt++;
			f[prime[i]] = 1;
		}
	}
	cout << endl;
//	cout << cnt << endl;
	return 0;
}
/*
10000
*/
