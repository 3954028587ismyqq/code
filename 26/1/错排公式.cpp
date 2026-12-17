#include <iostream>
using namespace std;

typedef long long ll;
const int N = 1e3 + 9;

int n;
long long f[N];
//f[n] = (n - 1) * (f[n - 1] + f[n - 2])
int main() {
	cin >> n;
	f[1] = 0;
	f[2] = 1;
	for (int i = 3; i <= n; i++) {
		f[i] = (i - 1) * (f[i - 1] + f[i - 2]);
	}
	cout << f[n] << endl;
	return 0;
}
/*
1 0
2 1
3 2
4
1 2 3 4
^2,3,4 		3
  ^3,4 		2
    ^4 		1
      ^		0
1 2 3 4

2 1 4 3
2 3 4 1
2 4 1 3

3 1 4 3
3 4 1 2
3 4 2 1

4
*/
