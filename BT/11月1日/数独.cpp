#include <iostream>
#include <set>
using namespace std;

bool isValidGroup(int group[9]) {
    set<int> s;
    for (int i = 0; i < 9; i++) {
        if (group[i] < 1 || group[i] > 9 || !s.insert(group[i]).second) {
            return false;
        }
    }
    return true;
}
int main() {
    int a[9][9];
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            cin >> a[i][j];
        }
    }
    for (int i = 0; i < 9; i++) {
//        cout << "row " << i << ": ";
        if (!isValidGroup(a[i])) {
            cout << "No\n";
            return 0;
        }
    }
    for (int j = 0; j < 9; j++) {
//        cout << "column " << j << ": ";
        int column[9];
        for (int i = 0; i < 9; i++) {
            column[i] = a[i][j];
        }
        if (!isValidGroup(column)) {
            cout << "No\n";
            return 0;
        }
    }
    for (int blockRow = 0; blockRow < 3; blockRow++) {
        for (int blockCol = 0; blockCol < 3; blockCol++) {
//            cout << "3x3 " << blockRow * 3 + blockCol << ": ";
            int block[9];
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    block[i * 3 + j] = a[blockRow * 3 + i][blockCol * 3 + j];
                }
            }
            if (!isValidGroup(block)) {
                cout << "No\n";
                return 0;
            }
        }
    }
    cout << "Yes\n";
    return 0;
}
