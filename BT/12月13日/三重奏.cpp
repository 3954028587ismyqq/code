#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int N = 400; // 定义最大数组大小
ll n, dp[N]; // dp[]是每位全为一的数字的数组
set<ll> st; // 使用set来存储不重复的结果
vector<ll> v;

int main() {
	dp[0] = 1; // 初始化dp[0]为1
    // 填充dp数组，其中dp[i]表示i位全为一的数字
    for (ll i = 1; i < 12; ++i) {
        dp[i] = dp[i - 1] + pow(10, i); // 递推公式
    }
    cin >> n; // 输入n的值
	// 三重循环暴力枚举
	for (ll i = 0; i < 12; ++i) {
		for (ll j = 0; j < 12; ++j) {
			for (ll k = 0; k < 12; ++k) {
//				cout<<dp[i] + dp[j] + dp[k]<<endl;
				st.insert(dp[i] + dp[j] + dp[k]);// 将结果加入set中以去重
			}
		}
	}
	v.assign(st.begin(), st.end());
	cout<<v[n-1]<<endl;
    return 0;
}
//  O(11+12^3+1)
// =O(1)
