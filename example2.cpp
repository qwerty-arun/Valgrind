// Example-2: Use After Free

/*
Fix:
delete x;
x = nullptr;
*/

#include <iostream>
using namespace std;

int main() {
    int* x = new int(10);
    delete x;
    cout << *x << endl; // ❌ use after free
}