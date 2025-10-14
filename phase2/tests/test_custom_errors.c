// Test file specifically for the custom error rules defined in yacc_code.y

int main() {
    int x = 10;
    int y = 20;
    int i;
    
    // Error 1: Missing closing parenthesis in IF statement
    // This should trigger: "IF statement doesnt have right bracket"
    if (x > 5 {
        y = 30;
    }
    
    // Valid code after error
    int a = 5;
    
    // Error 2: Missing closing parenthesis in WHILE loop
    // This should trigger: "Right bracket missing in the WHILE loop"
    while (a < 10 {
        a++;
    }
    
    // Valid code continues
    int b = 15;
    
    // Error 3: Missing closing parenthesis in FOR loop
    // This should trigger: "Right bracket missing in the FOR loop"
    for (i = 0; i < 10; i++ {
        b = b + i;
    }
    
    // Another IF error
    if (b > 0 {
        int temp = 100;
    }
    
    // Another WHILE error
    while (x < 100 {
        x = x + 5;
    }
    
    // Another FOR error
    for (int j = 0; j < 5; j++ {
        y = y + j;
    }
    
    // Error in declaration (should be caught by error recovery rules)
    int invalid variable name;
    
    // Valid statement
    int valid = 50;
    
    // Nested IF with error
    if (valid > 0) {
        if (x > 10 {
            y = 200;
        }
    }
    
    return 0;
}

