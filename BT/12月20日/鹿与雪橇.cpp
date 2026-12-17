#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int n,m;
vector<int> a;
int main(){
    cin>>n>>m;
    a.resize(n);
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    sort(a.begin(),a.end());
    for(int i=1;i<=m;i++){
        a[i] = a[i] + a[i-1];
    }
//	for(auto i:a){
//		cout<<i<<" ";
//	}
//	cout<<endl;
    while(m--){
        int t;
        cin>>t;
        //找到小于等于t的最大的数
        long long x = upper_bound(a.begin(),a.end(),t) - a.begin() - 1;
        cout<<x+1<<endl;
    }
    return 0;
}
