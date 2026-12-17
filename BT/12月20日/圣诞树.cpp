#include <iostream>
#include <cmath>
using namespace std;


int main() {
    long long a,m,l,r;
    long long L,R;
    cin>>a>>m>>l>>r;
    if(l>=a){
        L=a+ceil((l-a)/double(m))*m;
    }else{
        L=a;
    }
//	cout<<"L"<<L<<endl;
    if(r>=a){
        R=a+ceil((r-a)/double(m))*m;
    }else{
        cout<<0<<endl;
    }
//	cout<<"R"<<R<<endl;
    cout<<ceil((R-L)/double(m))<<endl;
}
/*

-2 2 1 1

M: 2
|__ __ __ __ __ _ _ _ _ _ _ _ _ _ _ __ __ __ __ __ __|
 -5 -4 -3 -2 -1 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15
	       !      !
           a      rl



*/
