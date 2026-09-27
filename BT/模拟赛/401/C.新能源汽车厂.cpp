#include <iostream>
using namespace std;


int n, m;
int a[100010];
int b[100010];
int ca[400010];
int la[400010];
int cb[400010];
int lb[400010];
int cs[400010];
void build(int id, int l, int r) {
	if (l == r) {
		ca[id] = a[l];
		cb[id] = b[r];
		cs[id] = a[l] * a[r];
		return;
	}
	int mid = (l + r) >> 1; 
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	ca[id] = ca[id << 1] + ca[id << 1 | 1];
	cb[id] = cb[id << 1] + cb[id << 1 | 1];
	cs[id] = cs[id << 1] + cs[id << 1 | 1];
	return;
}
void add(int id, int l, int r, int x, int y, int k) {
	if (x <= l && r <= y) {
		ca[id] += (r - l + 1) * k;
		cs[id] = ca[id] * cb[id];
		return;
	}
	int mid = (l + r) >> 1;
	if (x <= mid) add(id << 1, l, mid, x, y, k);
	if (y > mid) add(id << 1 | 1, mid + 1, r, x, y, k);
	ca[id] = ca[id << 1] + ca[id << 1 | 1];
	cb[id] = cb[id << 1] + cb[id << 1 | 1];
	cs[id] = cs[id << 1] + cs[id << 1 | 1];
	return;
}
void set(int id, int l, int r, int x, int y, int k) {
	if (x <= l && r <= y) {
		cb[id] = (r - l + 1) * k;
		cs[id] = ca[id] * cb[id];
		return;
	}
	int mid = (l + r) >> 1;
	if (x <= mid) add(id << 1, l, mid, x, y, k);
	if (y > mid) add(id << 1 | 1, mid + 1, r, x, y, k);
	ca[id] = ca[id << 1] + ca[id << 1 | 1];
	cb[id] = cb[id << 1] + cb[id << 1 | 1];
	cs[id] = cs[id << 1] + cs[id << 1 | 1];
	return;
}
int main() {
	
	return 0;
}
