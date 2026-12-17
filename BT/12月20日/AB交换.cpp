#include <iostream>
#include <cstring>
using namespace std;


string s1;
int n,t;
int main() {
    cin>>n;
    while(n--){
        int l=-1,r=-1;
        cin>>t;
        cin>>s1;
        for(int i=0;i<s1.size();i++){
            char c=s1[i];
            if(c=='A' && l==-1){
                l=i;
            }
            if(c=='B'){
                r=i;
            }
        }
		if(r!=-1 && l!=-1 && l < r){
			cout<<r-l<<endl;
		}else{
			cout<<0<<endl;
		}
    }
}
