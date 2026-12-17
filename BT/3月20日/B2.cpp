#include <algorithm>
#include <iostream>
using namespace std;
using niu = pair<double, double>;


uint64_t n, w;
double x, y;
niu a[300];
int main() {
	cin >> n >> w;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].first >> a[i].second;
	}
	sort(a + 1, a + n + 1, [](niu a, niu b){
		return (a.second * b.first) > (b.second * a.first);
		});
	//cout << endl;
	//for (int i = 1; i <= n; i++) {
	//	cout << a[i].first << " " << a[i].second << endl;
	//}
	cout << endl;
	int top = 1;
	while (x < w) {
		x += a[top].first;
		y += a[top].second;
		top++;
	}
	cout << x << " " << y << endl;
	cout << y / x << endl;
	printf("%d", int((y / x + 0.000000001) * 1000));
	return 0;
}
/*
30 845
4 830
25 858
20 684
24 797
3 98
30 847
28 710
41 716
61 933
46 583
55 652
35 368
77 809
82 772
53 493
85 789
40 369
66 587
37 328
98 857
72 529
66 442
68 379
69 271
81 302
87 227
18 32
51 44
51435 540
44730 445
*/
