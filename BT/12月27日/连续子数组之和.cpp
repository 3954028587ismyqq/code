#include <iostream>
#include <algorithm> 
using namespace std;


int t,n;
int ans,sum;
int a[200005];
int main(){
//	cout<<(4^143741 % 2)<<endl;
//	return 0;
	scanf("%d",&t);
	while(t--){
		scanf("%d",&n);
		for(int i=1;i<=n;i++){
			scanf("%d",a+i);
		}
		ans=a[1],sum=a[1];
		for(int i=1;i<n;i++){
			if((a[i+1]^a[i])%2){
				sum = max(sum+a[i+1],sum);
			}else{
				sum = a[i+1];
			}
			cout<<a[i]<<endl;
			ans = max(ans,sum);
			cout<<a[i+1]<<"~";
		}
		cout<<ans<<endl;
	}
	return 0;
}



