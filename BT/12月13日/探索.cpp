#include <bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 1e6 + 10, mod = 1e9 + 7;


int main() {
    int n, ans = 0;
    cin>>n;
    int ql[maxn] = {0};
    int a[maxn] = {0};
    int f[maxn] = {0}; // 初始化数组
    stack<int> t[maxn];

    for (int i = 1; i <= n; ++i) {
        int opt, x;
        cin>>opt>>x;
        if (opt == 1) {
            ql[i] = 1; 
            t[x].push(i);
        } 
        else if (t[x].empty()) {
            cout<<-1<<endl;
            return 0;
        } else {
            a[t[x].top()]++;
            f[t[x].top()] = 1;
            a[i + 1]--;
            t[x].pop();
        }
        for (int i = 1, cnt = 0; i <= n; ++i) {
            cnt += a[i];
            ans = max(ans, cnt);
        }
        cout<<ans<<endl;
    }
    
    return 0;
}
