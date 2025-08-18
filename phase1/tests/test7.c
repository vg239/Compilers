//Test with mixed comment scenarios and edge cases
#include<stdio.h>

/* First multiline comment */
// Single line comment after multiline

#define BUFFER_SIZE 256
#define MESSAGE "Hello, World!"

/* 
 * Another multiline comment
 * with multiple lines
 * and proper formatting
 */

int main()
{
    // Comment before variable declaration
    char buffer[BUFFER_SIZE];
    
    /* Inline comment */ int value = 42;
    
    // Testing string constants and format specifiers
    printf("Integer: %d\n", value);
    printf("String: %s\n", MESSAGE);
    printf("Character: %c\n", 'X');
    printf("Float: %f\n", 3.14159);
    printf("Unsigned: %u\n", 123U);
    
    /* Comment before if statement
       Testing logical operators */
    if (value > 0 && value < 100) {
        printf("Value is in range\n");
    }
    
    // Testing all bracket types
    int array[] = {1, 2, 3, 4, 5};
    
    /* Final multiline comment
       before return statement */
    return 0;
}

/* Comment after main function */
