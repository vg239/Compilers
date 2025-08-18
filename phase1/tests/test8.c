//Test file with deliberate errors for error detection
#include<stdio.h>

/* Unmatched comment start - this should cause an error

#define PI 3.14

int main()
{
    // Incomplete string literal
    char* str1 = "This string is not closed;
    char* str2 = "This one is closed";
    
    // Multiple dots in number (should be caught as error)
    float bad_number = 123.45.67;
    float good_number = 123.45;
    
    // Invalid identifiers with @ symbol
    int valid_var = 100;
    int @invalid_var1 = 200;  // Should be caught as error
    char user@name = 'U';     // Should be caught as error
    
    // Valid character constants
    char ch1 = 'A';
    char ch2 = 'z';
    char ch3 = '9';
    
    // Testing signed numbers
    int positive = +500;
    float negative = -123.456;
    
    // Another incomplete string
    printf("This message is incomplete
    
    /* This multiline comment is also incomplete...
    
    return 0;
}
