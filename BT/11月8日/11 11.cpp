#include <bits/stdc++.h>
using namespace std;


int main(){
	bool flag;
	string s;
	int n,t,cnt=0;
	cin >> n;
	int a[n+1];
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=n;i++){
		int d;
		if(i < 10){
			d=i;
		}else if(i%10 == i/10){
			d=i%10;
		}else{
			continue;
		}
		if(d <= a[i]){
			cnt++;
//			cout<<i<<"月"<<d<<"日"<<"cnt="<<cnt<<endl;
		}
		if(d*10+d <= a[i]){
			cnt++;
//			cout<<i<<"月"<<d*10+d<<"日"<<"cnt="<<cnt<<endl;
		}
	}
	cout << cnt << endl;
	return 0;
}
