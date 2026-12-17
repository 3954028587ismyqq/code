#include <iostream>
#include <vector>
#define int long long
using namespace std;

// 自定义 gcd 函数
long long gcd(long long a, long long b) {
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}
signed main() {
    int l, r,m=1e18;
	cin >> l >>r;
    for(int w=r - l;w>0;--w){
        for(int i=l;i+w<= r; ++i){
            if(gcd(i,i + w)== 1){
				cout<<w<<endl;
				return 0;
			}
        }
    }
	cout << m << endl;
    return 0;
}
