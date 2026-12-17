#include <iostream>
#include <algorithm>
using namespace std;


long long a, b, ans = 0;
long long dir[] = {
	1, 2, 4, 8, 16, 32, 
	64, 128, 256, 512, 1024, 
	2048, 4096, 8192, 16384, 32768, 
	65536, 131072, 262144, 524288, 1048576, 
	2097152, 4194304, 8388608, 16777216, 33554432, 
	67108864, 134217728, 268435456, 536870912, 1073741824
};
int main() {
	cin >> a >> b;
	long long t1, t2;
	t2 = upper_bound(dir + 1, dir + 31, b / a) - dir;
	t1 = t2 - 1;
	cout << min(abs(a * dir[t1] - b) + t1, abs(a * dir[t2] - b) + t2) << endl;
	return 0;
}
/*
850453387
265587353

*/
