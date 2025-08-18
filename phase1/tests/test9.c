//Test file with nested comments and complex scenarios
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_STUDENTS 50
#define PASS_GRADE 60.0

/* 
 * This is a comprehensive test file
 * that includes various lexical elements
 * including nested comment scenarios
 */

// Function declaration
int calculate_average(int scores[], int count);

int main()
{
    /* Variable declarations with different types */
    int student_count = 0;
    float grades[MAX_STUDENTS];
    char student_names[MAX_STUDENTS][50];
    
    // Input student data
    printf("Enter number of students: ");
    // scanf("%d", &student_count);  // Commented out for testing
    
    /* Loop through students
       // This is a single line comment inside multiline
       and collect their grades */
    for (int i = 0; i < student_count; i++) {
        printf("Enter grade for student %d: ", i + 1);
        // scanf("%f", &grades[i]);  // Another commented line
        
        /* Check if grade is valid
           Valid range is 0.0 to 100.0 */
        if (grades[i] >= 0.0 && grades[i] <= 100.0) {
            if (grades[i] >= PASS_GRADE) {
                printf("Student %d: PASS\n", i + 1);
            } else {
                printf("Student %d: FAIL\n", i + 1);
            }
        }
    }
    
    // Calculate class statistics
    float total = 0.0;
    for (int j = 0; j < student_count; j++) {
        total += grades[j];
    }
    
    float average = total / student_count;
    
    /* Display results with various format specifiers */
    printf("Class Average: %f\n", average);
    printf("Total Students: %d\n", student_count);
    printf("Pass Grade Threshold: %f\n", PASS_GRADE);
    
    /* Multi-line comment at end
       Testing comment handling
       before program termination */
    return 0;
}

// Function definition outside main
int calculate_average(int scores[], int count) {
    /* Simple average calculation function */
    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += scores[i];
    }
    return sum / count;
}
