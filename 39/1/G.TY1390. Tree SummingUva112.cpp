#include <iostream>
using namespace std;


struct p {
	int w;
	p* l;
	p* r;
};
char PassNone() {
	char c;
	do{
		c = getchar();
	}while((c < '0' || c > '9') && (c != '(' || c != ')'));
	return c;
}
