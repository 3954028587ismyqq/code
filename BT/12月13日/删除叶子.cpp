#include <bits/stdc++.h>
#include <numeric>
using namespace std;


int n;
struct Edge;
map<int, Edge*> edges; // 边表
struct Edge {
    int id;
    vector<Edge*> nexts;
    int get_child_num(Edge* parent=nullptr) {
//		cout<<"\tget"<<this->id<<endl;
        int sum = 1;
        for(Edge* e : nexts){
            if(e==parent) continue;
			int t=e->get_child_num(this);
            sum += t;
//			cout<<"\tsum+="<<t<<" sum="<<sum<<endl;
        }
        return sum;
    }
};
signed main() {
    cin >> n; // 节点数
    for(int i = 0; i < n-1; i++) {
        int u, v;
        cin >> u >> v;
        if(edges.find(u) == edges.end()) {
            edges[u] = new Edge{u, {}};
        }
        if(edges.find(v) == edges.end()) {
            edges[v] = new Edge{v, {}};
        }
        edges[u]->nexts.push_back(edges[v]);
        edges[v]->nexts.push_back(edges[u]);
    }
//    cout<<edges.size()<<endl;
    int minn=numeric_limits<int>::max();
    for(auto e : edges[1]->nexts){
//        cout<<"in not"<<e->id<<endl;
        minn = min(minn, edges[1]->get_child_num(e));
    }
    cout<<minn<<endl;
    return 0;
}
