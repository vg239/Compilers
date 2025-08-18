//Test with all C keywords and complex structures
#include<stdio.h>

/* Testing all supported keywords
   and complex program structure */

// Function prototypes
extern int external_func(void);
static void internal_func(void);

// Structure and union definitions
struct student {
    char name[50];
    int age;
    float gpa;
};

union data {
    int integer;
    float floating;
    char character;
};

enum colors {
    RED,
    GREEN,
    BLUE
};

typedef struct student Student;

int main()
{
    // Variable declarations with different types
    auto int local_var = 5;
    register int fast_var = 10;
    const int constant_val = 100;
    volatile int changing_val = 0;
    static int persistent_var = 0;
    
    unsigned int positive_only = 255;
    signed int can_be_negative = -50;
    short int small_num = 32767;
    long int big_num = 1000000;
    double precision = 3.141592653589793;
    
    Student student1;
    enum colors favorite = RED;
    
    // Control structures
    for (int i = 0; i < 10; i++) {
        if (i % 2 == 0) {
            continue;
        }
        
        switch (i) {
            case 1:
                printf("One\n");
                break;
            case 3:
                printf("Three\n");
                break;
            default:
                printf("Other: %d\n", i);
                break;
        }
    }
    
    // While and do-while loops
    int counter = 0;
    while (counter < 5) {
        counter++;
    }
    
    do {
        counter--;
    } while (counter > 0);
    
    // Goto statement
    if (favorite == RED) {
        goto end_program;
    }
    
    // Size calculation
    printf("Size of int: %u\n", sizeof(int));
    
    end_program:
    return 0;
}
