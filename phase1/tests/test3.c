//Test with multiline comments and nested structures
#include<stdio.h>
#include<stdlib.h>

/* This is a multiline comment
   that spans several lines
   and tests the comment handling */

#define MAX_SIZE 100
#define PI 3.14159

int main()
{
    // Single line comment before declarations
    int numbers[MAX_SIZE];
    float radius = 5.0;
    char grade = 'A';
    double area;
    
    /* Calculate area of circle
       using the defined constant PI */
    area = PI * radius * radius;
    
    // Print results with format specifiers
    printf("Radius: %f\n", radius);
    printf("Area: %f\n", area);
    printf("Grade: %c\n", grade);
    
    /* Multi-line comment at the end
       of the program */
    return 0;
}
