#include <bits/stdc++.h>
using namespace std;

int main() {
    int price6, price8, price12, ds;
    cin >> ds >> price6 >> price8 >> price12;

    int min_cost = 1e18;

    // 穷举 6 个、8 个和 12 个包装的数量
    for (int x6 = 0; x6 <= ds / 6; x6++) { // x6 表示使用的6个包装的数量
        for (int x8 = 0; x8 <= ds / 8; x8++) { // x8 表示使用的8个包装的数量
            for (int x12 = 0; x12 <= ds / 12; x12++) { // x12 表示使用的12个包装的数量
                int total_eggs = x6 * 6 + x8 * 8 + x12 * 12; // 计算总的鸡蛋数量
                int total_cost = x6 * price6 + x8 * price8 + x12 * price12; // 计算花费
                // 如果鸡蛋数量满足需求，更新最小费用
                if (total_eggs >= ds) {
                    min_cost = min(min_cost, total_cost);
                }
            }
        }
    }
   cout <<min_cost << endl;
    return 0;
}
