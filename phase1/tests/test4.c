//Test with various operators and constants
#include<stdio.h>

int main()
{
    // Testing different numeric constants
    int positive = +123;
    int negative = -456;
    float decimal = 3.14;
    float scientific = -2.5;
    
    // Testing all operators
    int a = 10, b = 5;
    int sum = a + b;
    int diff = a - b;
    int product = a * b;
    int quotient = a / b;
    int remainder = a % b;
    
    // Comparison operators
    if (a >= b && a != b) {
        printf("a is greater than b\n");
    }
    
    if (a <= 20 || b == 5) {
        printf("Condition satisfied\n");
    }
    
    // Increment and decrement
    a++;
    --b;
    
    /* Testing various format specifiers
       and string constants */
    printf("Sum: %d, Difference: %d\n", sum, diff);
    printf("Product: %d, Quotient: %d\n", product, quotient);
    printf("Remainder: %d\n", remainder);
    
    return 0;
}
