#include <iostream>
#include <math.h>
using namespace std;

int main(){
    long long n;
    cin >> n;
//	if(n<0){
//		cout<<-1<<endl;
//		return 0;
//	}
    long long x = 1;
    while(pow(x,x)<n){
//		cout <<"x^x="<<pow(x,x)<<" x="<<x<<endl;
        x++;
    }
//	cout<<"pow(x,x)==n="<<(pow(x,x)==n)<<" pow(x,x)="<<pow(x,x)<<" x="<<x<<" n="<<n<<endl;
    cout << (pow(x,x)==n ? x : -1) << endl;
    return 0;
}
