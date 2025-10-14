// Test file with intentional syntax errors
#include <stdio.h>

int main() {
    // Error 1: Missing semicolon
    int x = 10
    
    // Error 2: Unmatched parentheses
    int y = (5 + 3 * 2;
    
    // Error 3: Invalid array declaration
    int arr[] = {1, 2, 3;
    
    // Error 4: Undeclared variable
    z = 100;
    
    // Error 5: Missing closing brace for if statement
    if (x > 5) {
        x = x + 1;
    
    // Error 6: Invalid assignment
    5 = x;
    
    // Error 7: Missing right operand
    int result = x +;
    
    // Error 8: Invalid function call
    printf("Hello, world!"
    
    // Error 9: Double declaration
    int x = 20;
    
    return 0;
}
