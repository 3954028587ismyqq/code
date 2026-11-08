#include<bits/stdc++.h>
#include<iomanip>
using namespace std;
int main(){
	double x,y,p;
	double n,a,b;
	cin>>x>>y>>n>>p;
	if(p>x){
		a=p-y;
	}
	else{
		
		a=p;
	}
	b=p*(n/10.0);
	if(a>b){
		cout<<fixed<<setprecision(2)<<b<<endl;
	}
	else if(b>a){
		cout<<fixed<<setprecision(2)<<a<<endl;
	}
	else if(a==b){
		cout<<fixed<<setprecision(2)<<a<<endl;
	}
	return 0;
}


