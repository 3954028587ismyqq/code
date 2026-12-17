#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S;
    cin >> S;
    int wb = 0, bt = M;
    int xwb = 0, xbt = 0;
    int mt = 0;
    for (int i = 0; i < N; ++i) {
        if(S[i] == '0'){
            //无计划，洗衣服
//            cout<<"无计划，洗衣服"<<endl;
            wb += xwb;
            bt += xbt;
            xwb = 0;
            xbt = 0;
        }else if(S[i] == '1'){
            //外出就餐,穿wb/bt，bt衣服优先
//            cout<<"外出就餐,穿wb/bt，bt衣服优先"<<endl;
            if(bt > 0){
//                cout<<"\tbt衣服"<<endl;
                bt--;
                xbt++;
            }else if(wb > 0){
//                cout<<"\twb衣服"<<endl;
                wb--;
                xwb++;
            }else{
                //没有衣服了,买wb衣服
//                cout<<"\t没有衣服了,买wb衣服"<<endl;
                mt++;
                xwb++;
            }
        }else{
            //去比赛，穿wb衣服
//            cout<<"去比赛，穿wb衣服"<<endl;
            if(wb > 0){
                wb--;
                xwb++;
            }else{
                //没有衣服了,买wb衣服
//                cout<<"\t没有衣服了,买wb衣服"<<endl;
                mt++;
                xwb++;
            }
        }
//        printf("wb=%d, bt=%d, xwb=%d, xbt=%d, mt=%d\n", wb, bt, xwb, xbt, mt);
    }
    cout << mt << endl;
    return 0;
}
