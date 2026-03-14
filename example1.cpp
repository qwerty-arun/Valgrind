// Example-1: Memory Leak

/*
Run:
valgrind --leak-check=full ./app

Fix:
delete[] arr;
*/

#include <iostream>
using namespace std;

int main() {
    int* arr = new int[10];
    arr[0] = 42;
    cout << arr[0] << endl;
    return 0; // forgot delete[]
}