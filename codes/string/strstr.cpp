#include <cstring>
#include <iostream>
using namespace std;
int main() {
    // strstr
    char Tc[] = "This is C-style string with an Egg.";
    char Sc[] = "Egg";
    if (auto res = strstr(Tc, Sc); res != nullptr) {
    cout << "found " << Sc << " at " << res - Tc << '\n';
    }
    // strtok
    char s[] = "a,b,c";

    char *token = strtok(s, ",");
    while (token) {
        cout << token << '\n';
        token = strtok(NULL, ",");
    }

    strncpy(dest, src, n); // No '\0'
    if (strcmp(a, b) == 0)
}
