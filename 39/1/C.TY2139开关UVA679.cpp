#include <iostream>
#include <algorithm>
using namespace std;


unsigned long long k, n;
unsigned long long id, now;
int main() {
	cin >> k >> n;
	id = 1, now = n;
	for (int i = 1; i < k; i++) {
		if (now % 2 == 0) {
//			cout << "right" << endl;
			(id <<= 1)++;
			now >>= 1;
		} else {
//			cout << "left" << endl;
			id <<= 1;
			(now >>= 1)++;
		}
//		cout << id << " " << now << endl;
	}
	cout << id << endl;
	return 0;
}
