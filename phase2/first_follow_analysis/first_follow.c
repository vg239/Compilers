#include "grammar.h"

// Add a terminal to the FIRST set of a non-terminal
bool add_first_set(Sets* sets, int nt_index, const char* terminal) {
    // Check if terminal is already in FIRST set
    for (int i = 0; i < sets->first_counts[nt_index]; i++) {
        if (strcmp(sets->first_sets[nt_index][i], terminal) == 0) {
            return false;  // Already present, no change
        }
    }
    
    // Add terminal to FIRST set
    strcpy(sets->first_sets[nt_index][sets->first_counts[nt_index]], terminal);
    sets->first_counts[nt_index]++;
    return true;  // Set changed
}

// Add a terminal to the FOLLOW set of a non-terminal
bool add_follow_set(Sets* sets, int nt_index, const char* terminal) {
    // Check if terminal is already in FOLLOW set
    for (int i = 0; i < sets->follow_counts[nt_index]; i++) {
        if (strcmp(sets->follow_sets[nt_index][i], terminal) == 0) {
            return false;  // Already present, no change
        }
    }
    
    // Add terminal to FOLLOW set
    strcpy(sets->follow_sets[nt_index][sets->follow_counts[nt_index]], terminal);
    sets->follow_counts[nt_index]++;
    return true;  // Set changed
}

// Add all elements of FIRST(from_nt) to FOLLOW(to_nt), excluding epsilon
bool add_first_to_follow(Sets* sets, int from_nt, int to_nt) {
    bool changed = false;
    
    for (int i = 0; i < sets->first_counts[from_nt]; i++) {
        if (add_follow_set(sets, to_nt, sets->first_sets[from_nt][i])) {
            changed = true;
        }
    }
    
    return changed;
}

bool first_contains_epsilon(Sets* sets, int nt_index) {
    return sets->first_has_epsilon[nt_index];
}

// Calculate FIRST set for a string of symbols
void first_of_string(Grammar* grammar, Sets* sets, char string[][MAX_SYMBOL_LENGTH], 
                   int length, char result[][MAX_SYMBOL_LENGTH], 
                   int* result_count, bool* has_epsilon) {
    *result_count = 0;
    *has_epsilon = true;
    
    for (int i = 0; i < length; i++) {
        const char* symbol = string[i];
        
        // If terminal, add to result and we're done
        if (is_terminal(grammar, symbol)) {
            // Add terminal to result
            strcpy(result[(*result_count)++], symbol);
            *has_epsilon = false;
            return;
        } 
        
        if (strcmp(symbol, "ε") == 0) {
            continue;  // Skip epsilon, continue to next symbol
        }
        
        // Non-terminal case
        int nt_index = find_non_terminal_index(grammar, symbol);
        if (nt_index != -1) {
            // Add all terminals from FIRST(symbol) to result
            for (int j = 0; j < sets->first_counts[nt_index]; j++) {
                bool already_exists = false;
                for (int k = 0; k < *result_count; k++) {
                    if (strcmp(result[k], sets->first_sets[nt_index][j]) == 0) {
                        already_exists = true;
                        break;
                    }
                }
                
                if (!already_exists) {
                    strcpy(result[(*result_count)++], sets->first_sets[nt_index][j]);
                }
            }
            
            // If FIRST(symbol) doesn't contain epsilon, we're done
            if (!sets->first_has_epsilon[nt_index]) {
                *has_epsilon = false;
                return;
            }
            
            // Otherwise, continue to the next symbol
        }
    }
}

// Compute FIRST sets for all non-terminals in the grammar
void compute_first_sets(Grammar* grammar, Sets* sets) {
    // Initialize FIRST sets
    for (int i = 0; i < grammar->num_non_terminals; i++) {
        sets->first_counts[i] = 0;
        sets->first_has_epsilon[i] = false;
    }
    
    bool changed = true;
    while (changed) {
        changed = false;
        
        // For each production rule
        for (int i = 0; i < grammar->num_rules; i++) {
            const char* lhs = grammar->rules[i].lhs;
            int nt_index = find_non_terminal_index(grammar, lhs);
            
            // If rule is epsilon (empty RHS), add epsilon to FIRST(lhs)
            if (grammar->rules[i].rhs_length == 0 || 
                (grammar->rules[i].rhs_length == 1 && strcmp(grammar->rules[i].rhs[0], "ε") == 0)) {
                if (!sets->first_has_epsilon[nt_index]) {
                    sets->first_has_epsilon[nt_index] = true;
                    changed = true;
                }
                continue;
            }
            
            // Process the right-hand side
            bool all_nullable = true;
            for (int j = 0; j < grammar->rules[i].rhs_length; j++) {
                const char* symbol = grammar->rules[i].rhs[j];
                
                // If terminal, add to FIRST(lhs) and break
                if (is_terminal(grammar, symbol)) {
                    if (add_first_set(sets, nt_index, symbol)) {
                        changed = true;
                    }
                    all_nullable = false;
                    break;
                }
                
                // If non-terminal, add all elements from FIRST(symbol) to FIRST(lhs)
                if (is_non_terminal(grammar, symbol)) {
                    int symbol_nt_index = find_non_terminal_index(grammar, symbol);
                    
                    // Add all terminals from FIRST(symbol) to FIRST(lhs)
                    for (int k = 0; k < sets->first_counts[symbol_nt_index]; k++) {
                        if (add_first_set(sets, nt_index, sets->first_sets[symbol_nt_index][k])) {
                            changed = true;
                        }
                    }
                    
                    // If FIRST(symbol) doesn't contain epsilon, we're done
                    if (!sets->first_has_epsilon[symbol_nt_index]) {
                        all_nullable = false;
                        break;
                    }
                    
                    // Otherwise, continue to the next symbol
                }
            }
            
            // If all symbols are nullable, add epsilon to FIRST(lhs)
            if (all_nullable && !sets->first_has_epsilon[nt_index]) {
                sets->first_has_epsilon[nt_index] = true;
                changed = true;
            }
        }
    }
}

// Compute FOLLOW sets for all non-terminals in the grammar
void compute_follow_sets(Grammar* grammar, Sets* sets) {
    // Initialize FOLLOW sets
    for (int i = 0; i < grammar->num_non_terminals; i++) {
        sets->follow_counts[i] = 0;
    }
    
    // Add end marker $ to FOLLOW(start_symbol)
    int start_index = find_non_terminal_index(grammar, grammar->start_symbol);
    add_follow_set(sets, start_index, "$");
    
    bool changed = true;
    while (changed) {
        changed = false;
        
        // For each production rule
        for (int i = 0; i < grammar->num_rules; i++) {
            const char* lhs = grammar->rules[i].lhs;
            int lhs_index = find_non_terminal_index(grammar, lhs);
            
            // For each non-terminal B in the RHS
            for (int j = 0; j < grammar->rules[i].rhs_length; j++) {
                const char* symbol = grammar->rules[i].rhs[j];
                
                // Skip if not a non-terminal
                if (!is_non_terminal(grammar, symbol)) {
                    continue;
                }
                
                int symbol_index = find_non_terminal_index(grammar, symbol);
                
                // Case 1: B is followed by some symbol
                if (j < grammar->rules[i].rhs_length - 1) {
                    // Calculate FIRST of the rest of the string
                    char rest[MAX_RULE_LENGTH][MAX_SYMBOL_LENGTH];
                    int rest_count = 0;
                    bool has_epsilon;
                    
                    // Extract the rest of the RHS
                    for (int k = j + 1; k < grammar->rules[i].rhs_length; k++) {
                        strcpy(rest[rest_count++], grammar->rules[i].rhs[k]);
                    }
                    
                    // Get FIRST of the rest
                    char first_of_rest[MAX_TERMINALS][MAX_SYMBOL_LENGTH];
                    int first_count;
                    first_of_string(grammar, sets, rest, rest_count, first_of_rest, &first_count, &has_epsilon);
                    
                    // Add all terminals from FIRST(rest) to FOLLOW(B)
                    for (int k = 0; k < first_count; k++) {
                        if (add_follow_set(sets, symbol_index, first_of_rest[k])) {
                            changed = true;
                        }
                    }
                    
                    // If FIRST(rest) contains epsilon, add FOLLOW(lhs) to FOLLOW(B)
                    if (has_epsilon) {
                        for (int k = 0; k < sets->follow_counts[lhs_index]; k++) {
                            if (add_follow_set(sets, symbol_index, sets->follow_sets[lhs_index][k])) {
                                changed = true;
                            }
                        }
                    }
                }
                // Case 2: B is at the end of the RHS
                else {
                    // Add FOLLOW(lhs) to FOLLOW(B)
                    for (int k = 0; k < sets->follow_counts[lhs_index]; k++) {
                        if (add_follow_set(sets, symbol_index, sets->follow_sets[lhs_index][k])) {
                            changed = true;
                        }
                    }
                }
            }
        }
    }
}
