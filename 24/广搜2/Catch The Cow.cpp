#include <algorithm>
#include <iostream>
#include <queue>
#include <map>
using namespace std;


struct p{
	int x;
	int d;
	p(int xx, int dd):x(xx), d(dd){}
	p():p(0,0){}
};
void bfs(int c, int x) {
	queue<p> q;
	q.push(p(c,x));
}
int t,c,x;
int main() {
	cin >> t;
	while(t--) {
		cin >> c >> x;
		bfs(c,x);
	}
}
