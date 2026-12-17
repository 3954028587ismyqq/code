#include <iostream>
#include <algorithm>
#include <vector>
#include <map>
using namespace std;


int n, k,ans=0;
vector<int> a;
map<int,int> b,e;
int main() {
    cin >> n >> k;
    //a
    a.resize(k+1);
    a[0]=-1;
    for(int i=1;i<=k;i++){
        cin >> a[i];
    }
    sort(a.begin(),a.end());
//	for(auto it :a){
//		cout<<it<<" ";
//	}
//	cout<<endl;
    if(k%2==0){
        for(int i = 1; i<=k; i+=2){
//			cout<<a[i+1]<<"-"<<a[i]<<endl;
            ans += a[i+1]-a[i];
        }
    }else{
        ans=2e5;
        b[0] = 0;
        e[k+1] = 0;
        for(int i=2; i<=k; i+=2){
            b[i] = b[i-2] + a[i] - a[i-1];
        }
        for(int i=k-1; i>0; i-=2){
            e[i] = e[i+2] + a[i+1] - a[i];
        }
        for(int i=1; i<=k; i+=2){
            ans = min(ans, b[i-1] + e[i+1]);
        }
        for(int i=2; i<=k; i+=2){
            ans = min(ans, b[i-2] + e[i+2] + a[i+1] - a[i]);
        }
    }
    cout << ans << endl;
    return 0;
}
/*





*/
