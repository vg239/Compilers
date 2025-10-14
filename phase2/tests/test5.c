#include <stdio.h>

int fn(int a, int b){
    printf("Hello, World!\n");
}

int main() {
    fn(5, 10);
    int z = 5;
    if(z > 0) 
        printf("Z is positive\n");
    else 
        printf("Z is non-positive\n");
    return 0;
    int numbers[5] = {1, 2, 3, 4, 5};
    char greeting[10] = "Hello";

    if (greeting[0] == 'H') {
        if (numbers[0] == 1)
            printf("Greeting starts with H and first number is 1");
        else
            printf("Greeting starts with H but first number is not 1");
    }
    else{
        printf("Greeting does not start with H");
        if(numbers[0] == 1)
            printf("First number is 1");
        else
            printf("First number is not 1");
    }

}
