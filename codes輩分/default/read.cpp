#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;
int main() {
    string str;
    while (getline(cin, str)) { // EOF break
        for (char &c : str)
            if (!isdigit(c))
        c = ' ';
        stringstream ss(str);
        int sum = 0, a = 0;
        while (ss >> a) {
            sum += a;
        }
        cout << sum << endl;
    }
    return 0;
}
