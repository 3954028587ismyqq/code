#include <iostream>
#include <vector>
#include <Sort>
#include <set>
using namespace std;


int n;
vector<int> b;
int main() {
	cin >> n; 
	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		b.push_back(x);
	}
	alg::sort(b, 2);
	for (int i : b) cout << i << " ";
	return 0;
}
/*

*/
