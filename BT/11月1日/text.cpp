#include <iostream>
using namespace std;


int num(char *str){
	int count = 0;
	while(true){
		if(*str == '\0'){
			return count;
		}
		if('0' <= *str <= '9')count++;
		str++;
	}
}
int main()
{
	char str[1024];
	cout<<"please input a string: ";
	cin.getline(str,1024);
	cout<<"char number is "<<num(str)<<endl;
	return 0;
}

