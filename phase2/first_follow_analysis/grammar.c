#include "grammar.h"

void init_grammar(Grammar* grammar) {
    grammar->num_terminals = 0;
    grammar->num_non_terminals = 0;
    grammar->num_rules = 0;
    strcpy(grammar->start_symbol, "");
}

void add_terminal(Grammar* grammar, const char* name) {
    if (grammar->num_terminals < MAX_TERMINALS) {
        strcpy(grammar->terminals[grammar->num_terminals].name, name);
        grammar->terminals[grammar->num_terminals].type = TERMINAL;
        grammar->num_terminals++;
    } else {
        printf("ERROR: Maximum number of terminals reached\n");
    }
}

void add_non_terminal(Grammar* grammar, const char* name) {
    if (grammar->num_non_terminals < MAX_NON_TERMINALS) {
        strcpy(grammar->non_terminals[grammar->num_non_terminals].name, name);
        grammar->non_terminals[grammar->num_non_terminals].type = NON_TERMINAL;
        grammar->num_non_terminals++;
    } else {
        printf("ERROR: Maximum number of non-terminals reached\n");
    }
}

void add_rule(Grammar* grammar, const char* lhs, char rhs[][MAX_SYMBOL_LENGTH], int rhs_length) {
    if (grammar->num_rules < MAX_RULES) {
        strcpy(grammar->rules[grammar->num_rules].lhs, lhs);
        grammar->rules[grammar->num_rules].rhs_length = rhs_length;
        
        for (int i = 0; i < rhs_length; i++) {
            strcpy(grammar->rules[grammar->num_rules].rhs[i], rhs[i]);
        }
        
        grammar->num_rules++;
    } else {
        printf("ERROR: Maximum number of rules reached\n");
    }
}

void set_start_symbol(Grammar* grammar, const char* name) {
    strcpy(grammar->start_symbol, name);
}

int find_non_terminal_index(Grammar* grammar, const char* name) {
    for (int i = 0; i < grammar->num_non_terminals; i++) {
        if (strcmp(grammar->non_terminals[i].name, name) == 0) {
            return i;
        }
    }
    return -1;  // Not found
}

int find_terminal_index(Grammar* grammar, const char* name) {
    for (int i = 0; i < grammar->num_terminals; i++) {
        if (strcmp(grammar->terminals[i].name, name) == 0) {
            return i;
        }
    }
    return -1;  // Not found
}

bool is_terminal(Grammar* grammar, const char* name) {
    return find_terminal_index(grammar, name) != -1;
}

bool is_non_terminal(Grammar* grammar, const char* name) {
    return find_non_terminal_index(grammar, name) != -1;
}

void print_grammar(Grammar* grammar) {
    printf("Grammar:\n");
    printf("--------\n\n");
    
    printf("Non-terminals: ");
    for (int i = 0; i < grammar->num_non_terminals; i++) {
        printf("%s ", grammar->non_terminals[i].name);
    }
    printf("\n\n");
    
    printf("Terminals: ");
    for (int i = 0; i < grammar->num_terminals; i++) {
        printf("%s ", grammar->terminals[i].name);
    }
    printf("\n\n");
    
    printf("Start symbol: %s\n\n", grammar->start_symbol);
    
    printf("Production rules:\n");
    for (int i = 0; i < grammar->num_rules; i++) {
        printf("%s -> ", grammar->rules[i].lhs);
        
        if (grammar->rules[i].rhs_length == 0) {
            printf("ε");  // Epsilon rule
        } else {
            for (int j = 0; j < grammar->rules[i].rhs_length; j++) {
                printf("%s ", grammar->rules[i].rhs[j]);
            }
        }
        
        printf("\n");
    }
    printf("\n");
}

void print_first_sets(Grammar* grammar, Sets* sets) {
    printf("FIRST Sets:\n");
    printf("-----------\n");
    
    for (int i = 0; i < grammar->num_non_terminals; i++) {
        printf("FIRST(%s) = { ", grammar->non_terminals[i].name);
        
        for (int j = 0; j < sets->first_counts[i]; j++) {
            printf("%s ", sets->first_sets[i][j]);
            if (j < sets->first_counts[i] - 1) {
                printf(", ");
            }
        }
        
        if (sets->first_has_epsilon[i]) {
            if (sets->first_counts[i] > 0) {
                printf(", ");
            }
            printf("ε");
        }
        
        printf(" }\n");
    }
    printf("\n");
}

void print_follow_sets(Grammar* grammar, Sets* sets) {
    printf("FOLLOW Sets:\n");
    printf("------------\n");
    
    for (int i = 0; i < grammar->num_non_terminals; i++) {
        printf("FOLLOW(%s) = { ", grammar->non_terminals[i].name);
        
        for (int j = 0; j < sets->follow_counts[i]; j++) {
            printf("%s ", sets->follow_sets[i][j]);
            if (j < sets->follow_counts[i] - 1) {
                printf(", ");
            }
        }
        
        printf(" }\n");
    }
    printf("\n");
}
