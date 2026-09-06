#include <iostream>
#include <vector>
#include <Sort>
#include <set>
using namespace std;


int n;
set<int> b;
int main() {
	cin >> n; 
	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		b.insert(x);
	}
	alg::sort(b, 0);
	for (int i : b) cout << i << " ";
	return 0;
}
/*

*/
