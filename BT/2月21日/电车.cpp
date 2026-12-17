#include <bits/stdc++.h>
using namespace std;


int n,m,h,t,sum;
int a[100005], b[100005];
int main(){
	cin>>t;
	while(t--){
		sum=0;
		cin >> n >> m >> h;
		for(int i=0;i<n;i++){
			cin >> a[i];
		}
		for(int i=0;i<m;i++){
			cin >> b[i];
		}
		sort(a, a+n, [](int a, int b){return a > b;});
		sort(b, b+m, [](int a, int b){return a > b;});
		for(int i=0;i<min(n,m);i++){
			sum += min(a[i] , b[i]*h);
		}
		cout<<sum<<endl;
	}
	return 0;
} 

