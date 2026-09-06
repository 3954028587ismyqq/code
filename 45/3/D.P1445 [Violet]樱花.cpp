# include <algorithm>
# include <cstdio>
# include <cstring>
# include <iostream>
using namespace std;
long long qqw, ans = -1, n;//qqw-指数个数,ans-存答案,n-输入数据
int num[20] = {0, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 33};
//素数(相乘即可超2e9)
//x-对应num数组内素数值,y-计算的次方数,t-当前数值,sum-当前指数的总值,因数个数是多少
void dfs(long long x, long long y, long long t, long long sum) {
	if (t > n)  return ;  //如果当前值超过n,返回
	if (x > 10) return ;   //超过数组内储存的值个数即返回
	if (sum > qqw) {//因数个数多，就用那个
		qqw = sum;
		ans = t;
	} else if (sum == qqw)
		ans = min(ans, t); 
	//因数个数相同，要看t和ans谁小取谁 因为题意要求，所有小于它的自然数的约数个数，都小于n的约数个数，如果是取了一个大的数，那么这个数必然存在一个数是（约数个数相同），就不满足"所有小于它的自然数的约数个数，都小于n的约数个数"
	
	
	for (int i = 1; i <= y; i++) {
		t *= num[x];
		if (t > n) return ;  //如果已经超范围n,返回
		dfs(x + 1, i, t, sum * (i + 1));   //枚举乘下一个素数的情况
	}
}

int main() {
	scanf("%d", &n);
	dfs(1, 31, 1, 1);
	cout << ans << endl;
	return 0;
}
