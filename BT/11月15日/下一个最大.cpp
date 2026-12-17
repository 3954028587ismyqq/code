#include <bits/stdc++.h>
using namespace std;


int main(){
	int n,a[205];
	cin>>n;
	for(int i=0;i<n;i++)cin>>a[i];
	int maxn=-1;
	for(int i=0;i<n;i++){
		if(maxn==-1 || maxn < a[i])maxn=a[i];
	}
	int res=-1;
	for(int i=0;i<n;i++){
		if(a[i] == maxn)continue;
		if(res==-1 || res < a[i])res=a[i];
	}
	cout << res << endl;
	return 0;
}
