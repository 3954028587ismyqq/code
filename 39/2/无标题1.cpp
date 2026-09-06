#include<bits/stdc++.h>
using namespace std;
char a[1005];
int b[1005];
int c[1005];
int main() {
	int n;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>a[i]>>b[i]>>c[i];
	}
	for(int i=0;i<n;i++){
		for(int j=i;j>=1;j--){
			if(b[j]<b[j-1]){
				swap(b[j],b[j-1]);
			}
			else{
				
				break;
			}
		}
		for(int k=i;k>=1;k--){
			if(c[k]<c[k-1]){
				swap(c[k],c[k-1]);
			}
			else{
				
				break;
			}
		}
	}
	for(int i=0;i<n;i++){
		cout<<a[i]<<endl;
	}
	return 0;
}

