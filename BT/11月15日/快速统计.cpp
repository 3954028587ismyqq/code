#include <bits/stdc++.h>
#define int long long
using namespace std;


typedef pair<int, int> pii;
const int N = 2e5 + 10;
int n,m;
int a[N],h[N];
signed main() {
    pii res;
    cin >> n >> m;
    for (int i = 1; i <= m; i++){
        cin >> a[i];
        h[a[i]]++;
        if(h[a[i]] == res.first){
            if(a[i] < res.second)res.second = a[i];
        }
        if(h[a[i]] > res.first){
            res.first = h[a[i]];
            res.second = a[i];
        }
        cout<<res.second<<endl;
    }
    return 0;
}
