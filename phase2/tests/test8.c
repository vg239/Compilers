// Test for procedure definitions and parameter handling
#include <stdio.h>

// Function prototypes
int add(int a, int b);
float compute_average(int scores[], int count);
void print_message(char msg[]);
int factorial(int n);

// Global array
int global_array[10];

// Implementation of add function
int add(int a, int b) {
    return a + b;
}

// Implementation of compute_average with array parameter
float compute_average(int scores[], int count) {
    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += scores[i];
    }
    return (float)sum / count;
}

// Implementation of print_message with string parameter
void print_message(char msg[]) {
    // Just a placeholder for testing
    int length = 0;
    while (msg[length] != '\0') {
        length++;
    }
}

// Recursive function to test procedure calling
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

// Main function to test everything
int main() {
    int numbers[5] = {10, 20, 30, 40, 50};
    
    // Test function calls
    int sum = add(5, 7);
    float avg = compute_average(numbers, 5);
    print_message("Hello, world!");
    int fact_result = factorial(5);
    
    return 0;
}
