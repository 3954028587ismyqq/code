#include <iostream>
#include <vector>
using namespace std;
using sv = vector<string>;

int n;
sv v;
int f(sv v){
	int maxn=0;
	for(int i=0;i<v.size();i++){
		sv tv{move(v)};
		v.erase(v.begin()+i);
		maxn = max(f(v),maxn);
		v = move(tv);
	}
	return maxn;
}
int main(){
	return 0;
}

