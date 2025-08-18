//Test with errors and edge cases that your parser should catch
#include<stdio.h>

/* This is an unmatched multiline comment
   The parser should detect this error

int main()
{
    // Incomplete string - missing closing quote
    char* message = "Hello World;
    
    // Invalid constant with multiple dots
    float invalid_float = 12.34.56;
    
    // Invalid token with @ symbol
    int @invalid_var = 10;
    char email@domain = 'x';
    
    // Valid character constant
    char letter = 'Z';
    
    // Testing signed constants
    int pos_num = +789;
    float neg_float = -12.45;
    
    printf("This string is incomplete
    
    return 0;
}
