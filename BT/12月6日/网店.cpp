#include <iostream>
#include <vector>

using namespace std;

int main() {
    int N, S, K;
    cin >> N >> S >> K;

    int total_price = 0;

    for (int i = 0; i < N; ++i) {
        int P, Q;
        cin >> P >> Q;
        total_price += P * Q;
    }
    int shipping_fee = (total_price >= S) ? 0 : K;
    int total_payment = total_price + shipping_fee;

    cout << total_payment << endl;

    return 0;
}
