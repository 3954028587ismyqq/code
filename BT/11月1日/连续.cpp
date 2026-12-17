#include <iostream>
using namespace std;

int main(){
    bool flag = false;
    int n;
	string s;
    cin >> n >> s;
    //(ab / ba) in s
    for(int i=0;i<n-1;i++){
        if(s[i] == 'a' && s[i+1] == 'b'){
            flag = true;
            break;
        }
        if(s[i] == 'b' && s[i+1] == 'a'){
            flag = true;
            break;
        }
    }
    cout << (flag? "Yes" : "No") << endl;
    return 0;
}
