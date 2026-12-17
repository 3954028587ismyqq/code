#include<bits/stdc++.h>
using namespace std;


map<string,int> mp{
    {"AB",1},
    {"BC",1},
    {"CD",1},
    {"DE",1},
    {"EA",1},
    {"AC",2},
    {"AD",2},
    {"BE",2},
    {"BD",2},
    {"CE",2},
};
string is(string s,string s2){
    int n1,n2;
    // string t,t2;
    if(!(mp.find(s)!=mp.end())){
        reverse(s.begin(),s.end());
    }
    if(!(mp.find(s2)!=mp.end())){
        //反转字符串s2
        reverse(s2.begin(),s2.end());
    }
//    cout<<s<<" "<<s2<<endl;
    n1=mp[s];
    n2=mp[s2];
//	cout<<n1<<" "<<n2<<endl;
    if(n1==n2){
        return "Yes";
    }else{
        return "No";
    }
}
int main() {
    string s,s2;
    cin>>s>>s2;
    cout<<is(s,s2)<<endl;
    return 0;
}
