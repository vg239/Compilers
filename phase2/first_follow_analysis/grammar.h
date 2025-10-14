#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NON_TERMINALS 100
#define MAX_TERMINALS 100
#define MAX_RULES 200
#define MAX_RULE_LENGTH 50
#define MAX_SYMBOL_LENGTH 30

// Types of symbols
typedef enum {
    TERMINAL,
    NON_TERMINAL,
    EPSILON
} SymbolType;

// Grammar symbol
typedef struct {
    char name[MAX_SYMBOL_LENGTH];
    SymbolType type;
} Symbol;

// Production rule
typedef struct {
    char lhs[MAX_SYMBOL_LENGTH];  // Left-hand side (non-terminal)
    char rhs[MAX_RULE_LENGTH][MAX_SYMBOL_LENGTH];  // Right-hand side symbols
    int rhs_length;  // Number of symbols on RHS
} Rule;

// Complete grammar
typedef struct {
    Symbol terminals[MAX_TERMINALS];
    int num_terminals;
    
    Symbol non_terminals[MAX_NON_TERMINALS];
    int num_non_terminals;
    
    Rule rules[MAX_RULES];
    int num_rules;
    
    char start_symbol[MAX_SYMBOL_LENGTH];
} Grammar;

// First and Follow sets
typedef struct {
    char first_sets[MAX_NON_TERMINALS][MAX_TERMINALS][MAX_SYMBOL_LENGTH];
    int first_counts[MAX_NON_TERMINALS];
    bool first_has_epsilon[MAX_NON_TERMINALS];
    
    char follow_sets[MAX_NON_TERMINALS][MAX_TERMINALS][MAX_SYMBOL_LENGTH];
    int follow_counts[MAX_NON_TERMINALS];
} Sets;

// Grammar operations
void init_grammar(Grammar* grammar);
void add_terminal(Grammar* grammar, const char* name);
void add_non_terminal(Grammar* grammar, const char* name);
void add_rule(Grammar* grammar, const char* lhs, char rhs[][MAX_SYMBOL_LENGTH], int rhs_length);
void set_start_symbol(Grammar* grammar, const char* name);
int find_non_terminal_index(Grammar* grammar, const char* name);
int find_terminal_index(Grammar* grammar, const char* name);
bool is_terminal(Grammar* grammar, const char* name);
bool is_non_terminal(Grammar* grammar, const char* name);

// Print functions
void print_grammar(Grammar* grammar);
void print_first_sets(Grammar* grammar, Sets* sets);
void print_follow_sets(Grammar* grammar, Sets* sets);

// First and Follow set calculation
void compute_first_sets(Grammar* grammar, Sets* sets);
void compute_follow_sets(Grammar* grammar, Sets* sets);
bool add_first_set(Sets* sets, int nt_index, const char* terminal);
bool add_follow_set(Sets* sets, int nt_index, const char* terminal);
bool add_first_to_follow(Sets* sets, int from_nt, int to_nt);
bool first_contains_epsilon(Sets* sets, int nt_index);
void first_of_string(Grammar* grammar, Sets* sets, char string[][MAX_SYMBOL_LENGTH], 
                    int length, char result[][MAX_SYMBOL_LENGTH], 
                    int* result_count, bool* has_epsilon);

#endif // GRAMMAR_H
