#include <iostream>
#include <unordered_map>
using namespace std;


int n;
long long road;
int a[40], b[40];
unordered_map<int, long long> a_road;
struct p {
	p* left;
	p* right;
	int val;
};
p *now, *last;
int main() {
	cin >> n;
	cin >> a[1];
	p *a_root = new p{nullptr, nullptr, a[1]};
//	printf("输入a[1]\n");
	for (int i = 2; i <= n; i++) {
		cin >> a[i];
//		printf("第%d个: %d\n", i, a[i]);
		road = 0;
		now = a_root;
		while (now != nullptr) {
			last = now;
			if (a[i] < now->val) {
//				printf("\tturn left\n");
				now = now->left;
				road = road << 1;
			} else {
//				printf("\tturn right\n");
				now = now->right;
				road = (road << 1) + 1;
			}
		}
		p *newNode = new p{nullptr, nullptr, a[i]};
		if (a[i] < last->val) {
			last->left = newNode;
		} else {
			last->right = newNode;
		}
		a_road[a[i]] = road;
//		long long t = 0;
//		while (road) {
//			t = t * 10 + (road & 1);
//			road >>= 1;
//		}
//		printf("\t路径: %lld\n", t);
	}
	cin >> b[1];
	p *b_root = new p{nullptr, nullptr, b[1]};
//	printf("输入b[1]\n");
	if (a[1] != b[1]) {
//		printf("b树根节点与a树根节点不匹配\n");
		cout << "NO" << endl;
		return 0;
	}
	for (int i = 2; i <= n; i++) {
		cin >> b[i];
//		printf("第%d个: %d\n", i, b[i]);
		road = 0;
		now = b_root;
		while (now != nullptr) {
			last = now;
			if (b[i] < now->val) {
//				printf("\tturn left\n");
				now = now->left;
				road = road << 1;
			} else {
//				printf("\tturn right\n");
				now = now->right;
				road = (road << 1) + 1;
			}
		}
		p *newNode = new p{nullptr, nullptr, b[i]};
		if (b[i] < last->val) {
			last->left = newNode;
		} else {
			last->right = newNode;
		}
		if (road != a_road[b[i]]) {
//			printf("\t与a树节点不匹配\n");
			cout << "NO" << endl;
			return 0;
		}
//		long long t = 0;
//		while (road) {
//			t = t * 10 + (road & 1);
//			road >>= 1;
//		}
//		printf("\t路径: %lld\n", t);
	}
	cout << "YES" << endl;
	return 0;
}
