#include<iostream>
using namespace std;
int main(){
	int k,s=0;
	cin>>k;
	int i=1;
	int n;
	while(s<k){
		s=s+(1/i);
		i++;
	}
	n=i;
	cout<<n<<endl;
	return 0;
	
}
