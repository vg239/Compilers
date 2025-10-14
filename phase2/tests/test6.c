#include <stdio.h>

struct Point {
    int x;
    char tag;
};

int add(int a, int b) {
    return a + b;
}

int main() {
    int a = 10, b = 20, res;
    int arr[5] = {1, 2, 3, 4, 5};
    struct Point p;

    p.x = 42;
    p.tag = 'Z';

    // Intentional error: missing closing parenthesis in if (should trigger your IF error rule)
    if (a < b {
        printf("a < b");
    }

    // Parser should recover and continue
    for (int i = 0; i < 3; i++) {
        res = add(a, i);
    }

    // Another valid block to ensure continued parsing
    while (res > 0) {
        res -= 2;
        if (res == 4) {
            break;
        }
    }

    // Assignment ops and array access
    a += 5;
    b -= 3;
    arr[0] = a + b;

    return 0;
}