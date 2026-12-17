#include <unordered_map>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;


int n;
unordered_map<int, int> m;
int f(int n){
	if (m[n] != 0){
		return m[n];
	}
	m[n] = f(ceil(n/2.0)) + f(floor(n/2.0));
	return m[n];
}
int main() {
	cin >> n;
	cout << f(n) << endl;
	return 0;
}
