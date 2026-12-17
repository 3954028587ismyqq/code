#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;


int n, cnt;
vector<int> v;
int main() {
	cin >> n;
	v.resize(n);
	for (int& it : v) cin >> it;
	sort(v.rbegin(), v.rend());
	cnt = 0;
	while (cnt < n && v[cnt] >= cnt) cnt++;
	cout << cnt << endl;
	return 0;
}
