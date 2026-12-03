#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
int main() {
    vector<int> V{7, 1, 2, 2};
    sort(V.begin(), V.end());
    do {
        print(V);
    } while (next_permutation(V.begin(), V.end()));

    sort(V.rbegin(), V.rend());
    do {
        print(V);
    } while (prev_permutation(V.begin(), V.end()));

    // max min
    auto It1 = min_element(V.begin(), V.end());
    cout << "min = " << *It1 << ", at index: " << It1 - V.begin() << endl;
    auto It2 = max_element(V.begin(), V.end());
    cout << "max = " << *It2 << ", at index: " << It2 - V.begin() << endl;
    // unique
    auto It = unique(V.begin(), V.end());
    V.erase(It, V.end());
    print(V); // 7 1 2
}
