#include <bits/stdc++.h>
using namespace std;


int t,n,sum;
int ca,cb;
string a[200005];
int main(){
	cin>>t;
	while(t--){
		sum=0;
		ca=0,cb=0;
		cin >> n;
		for(int i=0;i<n;i++){
			cin >> a[i];
		}
		for(int i=0;i<n;i++){
			if(a[i]=="A")ca++;
			if(a[i]=="B")cb++;
			if(a[i]=="AB")sum++;
			if(a[i]=="O")sum++;
		}
		cout << sum + max(ca,cb) << endl;
	}
	return 0;
} 

