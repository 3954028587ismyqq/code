#include<iostream>
#include<string>
#include<cstring>
#include<stack>
using namespace std;


int n, flag;
stack<int> s;
int topo[27];
int temp[27];
int map[27][27];
int indegree[27];
int TopoSort(int n) {
	flag = 1; 
	memcpy(temp, indegree, sizeof(indegree)); 
	int m = 0, cnt = 0;
	for (int i = 1; i <= n; i++)
		if (temp[i] == 0) {
			s.push(i);
			cnt++;
		}
	if (cnt == 0) return 0; 
	if (cnt > 1)flag = -1; 
	while (!s.empty()) {
		cnt = 0;
		int u = s.top();
		s.pop();
		topo[m++] = u; 
		for (int v = 1; v <= n; v++)
			if (map[u][v] && --temp[v] == 0) {
				s.push(v);
				cnt++;
			}
		if (cnt > 1) flag = -1; 
	}
	if (m < n) return 0; 
	return flag; 
}
int main() {
	int m, sign; 
	string str;
	while (cin >> n >> m && (n || m)) {
		memset(map, 0, sizeof(map));
		memset(indegree, 0, sizeof(indegree));
		sign = 0;
		for (int i = 1; i <= m; i++) {
			cin >> str;
			if (sign)continue; 
			int u = str[0] - 'A' + 1;
			int v = str[2] - 'A' + 1;
			map[u][v] = 1;
			indegree[v]++;
			int res = TopoSort(n);
			if (res == 0) { 
				printf("Inconsistency found after %d relations.\n", i);
				sign = 1;
			} else if (res == 1) { 
				printf("Sorted sequence determined after %d relations: ", i);
				for (int j = 0; j < n; j++)
					cout << char(topo[j] + 'A' - 1);
				printf(".\n");
				sign = 1;
			}
		}
		if (!sign) 
			printf("Sorted sequence cannot be determined.\n");
	}
	return 0;
}

