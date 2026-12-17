#include <iostream>
#include <algorithm>
using namespace std;


int n,k;
int a[50005],c[50005];
int l,r=2,ans;
int main(){
	cin>>n>>k;
    a[n+1] = 2100000000;
    for(int i=1;i<=n;i++){
        cin >> a[i];
    }
    sort(a+1,a+n+1);
//    for(int i=1;i<=n;i++){
//    	cout<<a[i]<<" ";
//	}
//	cout<<endl;
    for(int i=1;i<=n;i++){
        while(a[r] <= a[i]+k)r++;
        c[r] = max(c[r],r-i);
        l = max(c[i],l);
        ans = max(ans,l+r-i);
//        for(int j=1;j<=n;j++){
//        	if(j>=i-l && j<=r){
//	        	if(j==i){
//	        		cout<<"^|";
//				}else{
//					cout<<"^ ";
//				}
//			}else{
//				cout<<"  ";
//			}
//		}
//		cout<<"\t"<<l+r-i<<"\t";
//		cout<<"i="<<i<<" l="<<l<<" r="<<r;
//		cout<<endl;
    }
    cout << ans << endl;
	return 0;
}
/*
10 3
1 1 2 3 3 4 6 6 7 9
-----------|-------
10






*/
