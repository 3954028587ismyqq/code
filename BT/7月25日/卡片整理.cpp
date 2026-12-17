#include <iostream>
using namespace std;


int a[10001]; 
int n, x;     
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) { // Í°ÅÅÐò O(n + m)
		cin >> x;
		a[x]++; 
	}
	
	for (int i = 0; i <= 10000; i++) { 
		if (a[i] > 0) { 
			cout << i << " " << a[i] << endl;
		}
	}
	return 0; 
}

