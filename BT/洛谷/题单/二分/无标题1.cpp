#include<iostream>
using namespace std;
struct s {
	int g, p, t;
};
s a[100005];
bool use[100005];
int main() {
	int cnt = 0, x = 0;
	int n;
	cin >> n;
	int g, p, t;
	int k = 0;
	for (int i = 1; i <= n; i++) {
		cout<<"K="<<k<<endl;
		cin >> g >> p >> t;
		if (g == 0) {
			k += p;
			a[++cnt] = s{p, t};
		} else {
			for (int j = x; j <= cnt; j++) {
				cout<<"t-a[j].t="<<t-a[j].t<<endl;
				if (t - a[j].t > 45) {
					x++;
				} else {
					break;
				}
			}
			if (x > cnt){
				k += p;
				cout<<"x="<<x<<" "<<"cnt="<<cnt<<endl;
				}else {
				bool l = 0;
				for (int j = x; j <= cnt; j++) {
					cout<<"use[j]="<<use[j]<<" ";
					if (a[j].p >= p && !use[j]) {
						use[j] = 1;
						l = 1;
						break;
					}
				}
				cout<<endl;
				if(!l){
					k+=p;
				}
			}
		}
	}
	cout << k;
	return 0;
}
