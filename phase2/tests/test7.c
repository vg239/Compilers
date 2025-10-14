// Test for complex scoping and boundaries
#include <stdio.h>

// Global variables
int global_var = 10;
float pi = 3.14159;

// Struct definition
struct Point {
    int x;
    int y;
};

// Function with parameters and nested scopes
int calculate_area(int width, int height) {
    // Local variable
    int area;
    
    // Nested scope
    {
        int temp = width * 2;
        if (temp > 10) {
            int special_bonus = 5;
            area = width * height + special_bonus;
        } else {
            area = width * height;
        }
    }
    
    // Another nested scope with a loop
    for (int i = 0; i < 5; i++) {
        area += i;
    }
    
    return area;
}

// Main function
int main() {
    struct Point p1;
    p1.x = 5;
    p1.y = 10;
    
    int result = calculate_area(p1.x, p1.y);
    
    // Array with boundaries
    int matrix[3][4];
    
    // Nested loop to initialize array
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            matrix[i][j] = i * j;
        }
    }
    
    return 0;
}
