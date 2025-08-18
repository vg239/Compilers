//Comprehensive edge case testing for lexical analyzer
#include<stdio.h>

*/ // This should trigger "unmatched comment end" error

/* Valid multiline comment
   with proper start and end */

#define CONSTANT_VALUE 42
#define STRING_MACRO "Defined string"

int main()
{
    // Testing all types of constants
    int integers[] = {0, 123, 456, 789};
    float decimals[] = {0.0, 12.34, 567.89, 999.999};
    
    // Signed constants (positive and negative)
    int signed_positive = +100;
    int signed_negative = -200;
    float signed_float_pos = +3.14;
    float signed_float_neg = -2.71;
    
    // Character constants
    char letters[] = {'A', 'B', 'C', 'D'};
    char symbols[] = {'!', '@', '#', '$'};  // @ should cause error in identifier context
    
    // String constants and format specifiers
    printf("Testing format specifiers:\n");
    printf("Integer: %d\n", 42);
    printf("Float: %f\n", 3.14);
    printf("String: %s\n", "Hello");
    printf("Character: %c\n", 'X');
    printf("Unsigned: %u\n", 123);
    
    /* Testing header file vs regular string
       The lexer should distinguish context */
    
    // Incomplete string (should trigger error)
    char* incomplete = "This string has no end
    
    // Valid string
    char* complete = "This string is complete";
    
    // Multiple decimal points (should trigger error)
    float invalid_decimal = 12.34.56.78;
    
    // Invalid identifier with @ (should trigger error)
    int user@domain = 5;
    char email@provider = 'E';
    
    // All operators test
    int a = 10, b = 5;
    int result;
    
    result = a + b;   // Addition
    result = a - b;   // Subtraction
    result = a * b;   // Multiplication
    result = a / b;   // Division
    result = a % b;   // Modulus
    
    // Comparison operators
    if (a == b) result = 1;
    if (a != b) result = 2;
    if (a < b) result = 3;
    if (a > b) result = 4;
    if (a <= b) result = 5;
    if (a >= b) result = 6;
    
    // Logical operators
    if (a > 0 && b > 0) result = 7;
    if (a > 0 || b < 0) result = 8;
    
    // Assignment
    a = 15;
    
    // Increment/Decrement
    a++;
    ++a;
    b--;
    --b;
    
    /* This multiline comment
       will not be closed properly...
       
    return 0;
}
