#include <iostream>
using namespace std;


int n;
char op, x;
struct node {
	char val;
	node* left{nullptr};
	node* right{nullptr};
};
node* head;
node* root = head;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> op;
		if (op == 'i') {
			cin >> x;
			node* p = new node(x);
			root->right->left = p;
			p->right = root->right;
			p->left = root;
			root->right = p;
			// 插入后移动光标
			root = root->right;
		} else if (op == 'd') {
			node* t = root->right;
			root->right->right->left = root;
			root->right = root->right->right;
			delete t;
		} else if (op == 'f') {
			if (root->left != nullptr) {
				root = root->left;
			}
		} else if (op == 'b') {
			if (root->right != nullptr) {
				root = root->right;
			}
		}
	}
	root = head->right;
	while (root != nullptr) {
		cout << root->val;
		root = root->right;
	}
	return 0;
}
