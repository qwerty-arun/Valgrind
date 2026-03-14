# 🧠 Valgrind Tutorial (C++ Developer Friendly)

## What is Valgrind?

**Valgrind** is a **dynamic analysis tool** that runs your program in a virtual CPU and checks for:

- ❌ Memory leaks
- ❌ Invalid reads/writes
- ❌ Use of uninitialized memory
- ❌ Double free / mismatched delete
- ❌ Heap misuse

Think of it as **X-ray vision for memory bugs** 🩻

---

## When should YOU use Valgrind?

You should run Valgrind when:

- Your program crashes _sometimes_
- Output changes randomly
- You’re using `new`, `delete`, pointers, arrays
- STL containers behave oddly
- Embedded / robotics / real-time code misbehaves

---

## 1️⃣ Installing Valgrind

### Linux (Ubuntu / Debian)

```bash
sudo apt update
sudo apt install valgrind
```

### Check installation

```bash
valgrind --version
```

> ⚠️ Valgrind works best on **Linux**. On macOS it’s limited; on Windows use WSL.

---

## 2️⃣ Compile C++ Code Correctly (IMPORTANT)

Always compile **with debug symbols**:

```bash
g++ -g -O0 main.cpp -o app
```

Why?

- `-g` → source line numbers
- `-O0` → disables optimization (Valgrind accuracy)

---

## 3️⃣ Your First Valgrind Run

```bash
valgrind ./app
```

Typical output header:

```
==12345== Memcheck, a memory error detector
==12345== Command: ./app
```

---

# 🧪 C++ Examples (With Real Bugs)

---

## Example 1: Memory Leak

### ❌ Buggy Code

```cpp
#include <iostream>
using namespace std;

int main() {
    int* arr = new int[10];
    arr[0] = 42;
    cout << arr[0] << endl;
    return 0; // forgot delete[]
}
```

### Run Valgrind

```bash
valgrind --leak-check=full ./app
```

### Output (Important Part)

```
==12345== 40 bytes in 1 blocks are definitely lost
```

### ✅ Fix

```cpp
delete[] arr;
```

---

## Example 2: Use After Free

### ❌ Buggy Code

```cpp
#include <iostream>
using namespace std;

int main() {
    int* x = new int(10);
    delete x;
    cout << *x << endl; // ❌ use after free
}
```

### Valgrind Error

```
Invalid read of size 4
Address 0x... is freed
```

### ✅ Fix

```cpp
delete x;
x = nullptr;
```

---

## Example 3: Uninitialized Variable

### ❌ Buggy Code

```cpp
#include <iostream>
using namespace std;

int main() {
    int x;
    if (x > 0)
        cout << "Positive\n";
}
```

### Valgrind Warning

```
Conditional jump or move depends on uninitialised value(s)
```

### ✅ Fix

```cpp
int x = 0;
```

---

## Example 4: Invalid Array Access

### ❌ Buggy Code

```cpp
#include <iostream>
using namespace std;

int main() {
    int arr[5];
    arr[10] = 99; // ❌ out of bounds
}
```

### Valgrind Error

```
Invalid write of size 4
```

---

## Example 5: Mismatched new/delete

### ❌ Buggy Code

```cpp
int* p = new int[5];
delete p;   // ❌ should be delete[]
```

### Valgrind Error

```
Mismatched free() / delete / delete []
```

---

## 4️⃣ Most Useful Valgrind Commands

### Full Leak Report

```bash
valgrind --leak-check=full --show-leak-kinds=all ./app
```

### Track Origins of Errors

```bash
valgrind --track-origins=yes ./app
```

### Summary Only

```bash
valgrind --leak-check=summary ./app
```

---

## 5️⃣ Understanding Leak Types (VERY IMPORTANT)

| Leak Type           | Meaning                       |
| ------------------- | ----------------------------- |
| **definitely lost** | ❌ You leaked memory          |
| **indirectly lost** | ❌ Leaked via another pointer |
| **possibly lost**   | ⚠️ Suspicious                 |
| **still reachable** | Usually OK (global/static)    |

Focus on **definitely lost** first.

---

## 6️⃣ Valgrind + STL Example

### ❌ Buggy Vector Usage

```cpp
#include <vector>
int main() {
    std::vector<int>* v = new std::vector<int>(100);
    return 0; // leak
}
```

### Valgrind catches it

```
definitely lost: 400 bytes
```

### ✅ Fix

```cpp
delete v;
```

(or better 👇)

### ⭐ Best Practice

```cpp
std::vector<int> v(100);
```

---

## 7️⃣ Valgrind in Real Projects (Your Context)

Since you’re into:

- **Robotics**
- **Networking**
- **Systems & C++**

Valgrind is used in:

- ROS nodes
- Embedded Linux apps
- Network protocol simulators
- Game engines
- Aerospace flight software testing

---

## 8️⃣ Valgrind vs Sanitizers (Quick Tip)

| Tool                       | Best For              |
| -------------------------- | --------------------- |
| Valgrind                   | Deep memory analysis  |
| AddressSanitizer           | Faster runtime checks |
| UndefinedBehaviorSanitizer | UB detection          |

👉 In practice:

```bash
# Development
-fsanitize=address

# Debugging weird crashes
valgrind
```

---

## 9️⃣ Mini Practice Tasks (Try These!)

1. Write a program with:
   - double delete
   - memory leak
   - out-of-bounds write

2. Fix until Valgrind says:

```
ERROR SUMMARY: 0 errors
```

---
