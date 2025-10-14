// Test for complex expressions and operator precedence
#include <stdio.h>

int main() {
    int a = 5, b = 10, c = 15, d = 20;
    int result;
    
    // Test arithmetic operators and precedence
    result = a + b * c - d / 5;  // Should be: 5 + (10 * 15) - (20 / 5) = 5 + 150 - 4 = 151
    
    // Test parentheses for grouping
    result = (a + b) * (c - d) / 5;  // Should be: (5 + 10) * (15 - 20) / 5 = 15 * (-5) / 5 = -15
    
    // Test multiple assignment
    a = b = c = d = 5;  // All variables should be 5
    
    // Test compound assignment operators
    a += 10;  // a = 15
    b -= 2;   // b = 3
    c *= 2;   // c = 10
    d /= 5;   // d = 1
    
    // Test increment and decrement
    a++;      // a = 16
    ++b;      // b = 4
    c--;      // c = 9
    --d;      // d = 0
    
    // Test relational operators
    int flag = a > b && c < d || a != 0;
    
    // Test logical operators with precedence
    flag = !(a > b) && (c <= d) || (b >= a) && !(d < c);
    
    // Complex nested expression
    result = ((a + b) * c - (d * 3)) % 7 + (a > b ? a : b);
    
    // Complex condition
    if (a > 0 && b < 20 || c != 10 && !(d >= 0)) {
        result = 100;
    } else {
        result = 200;
    }
    
    return 0;
}
