#include<iostream>
#include<string.h>
#include<unordered_set>
#include<algorithm>
using ull = unsigned long long;
using namespace std;

const int N = 4e6 + 100;

char str[N];
int  n, ans;
ull  t1, t2, tl;
ull  p[N], h[N];
unordered_set<ull>sc;
ull func(int l, int r) {
	if (l > r) return 0;
	return  h[r] - h[l - 1] * p[r - l + 1];
	//*****
}
void init(int n) {
	memset(h, 0, sizeof(h));
	memset(p, 0, sizeof(p));
	ans = 0;
	sc.clear();
	p[0] = 1;
	
	for (int i = 1; i <= n; i++) {
		h[i] = h[i - 1] * (ull)131 + (ull)(str[i] - 'A' + 1);
		p[i] = p[i - 1] * (ull)131;
	}
}
void sol(int n) {
	for(int i = 1; i <= n; i++) {
		tl = 0;
		if (i == 1) {
			t1 = func(2, (n - 1) / 2 + 1);
			t2 = func((n - 1) / 2 + 2, n);
		} else if(i == n) {
			t1 = func(1, (n - 1) / 2);
			t2 = func((n - 1) / 2 + 1, n - 1);
		} else if (i == n / 2 + 1) {
			t1 = func(1, i - 1);
			t2 = func(i + 1, n);
		} else if (i <= n / 2) {
			tl = n / 2 + 1 - i;
			//*********
			t1 = func(1, i - 1) * p[tl] + func(i + 1, n / 2 + 1);
			t2 = func(n / 2 + 2, n);
		} else {
			tl = n - i;
			t1 = func(1, n / 2);
			t2 = func(n / 2 + 1, i - 1) * p[tl] + func(i + 1, n);
		}
		
		if (t1 == t2) {
			sc.insert(t1);
			ans = i;
		}
	}
}
void mycout(int n) {
	if (sc.size() == 0) {
		printf ("NOT POSSIBLE");
	} else if (sc.size() > 1) {
		printf ("NOT UNIQUE");
	} else {
		int cnt = 0;
		for (int i = 1; i <= n; i++) {
			if(ans == i) continue;
			printf("%c", str[i]);
			cnt ++;
			if (cnt == (n - 1) / 2) {
				printf("\n");
				break;
			}
			
		}
	}
}
int main () {
	while (scanf("%d", & n) != EOF) {
		scanf("%s", str + 1);
		if (n % 2 == 0) {
			printf("NOT POSSIBLE");
			continue;
		}
		
		init(n);
		
		sol(n);
		
		mycout(n);
		
	}
	return 0;
}


