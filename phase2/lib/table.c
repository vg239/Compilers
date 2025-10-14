#include "table.h"
#include <stdio.h>
#include <string.h>

struct ConstantTable const_T[1000];
struct SymbolTable sym_T[1000];
extern int yylineno;
extern int nesting_level;  // Current nesting level from parser
unsigned long hash(unsigned char *str);

int search_const_table(char *str) {
    unsigned long temp_val = hash((unsigned char *)str);
    int val = temp_val % 1000;

    if (const_T[val].exist == 0) {
        return 0;
    } else if (strcmp(const_T[val].constant_name, str) == 0) {
        return 1;
    } else {
        for (int i = val + 1; i != val; i = (i + 1) % 1000) {
            if (strcmp(const_T[i].constant_name, str) == 0) {
                return 1;
            }
        }
        return 0;
    }
}

void insert_const_table(char *name, char *type) {
    if (search_const_table(name)) {
        return;
    } else {
        unsigned long temp_val = hash((unsigned char *)name);
        int val = temp_val % 1000;

        if (const_T[val].exist == 0) {
            strcpy(const_T[val].constant_name, name);
            strcpy(const_T[val].constant_type, type);
            strcpy(const_T[val].assigned_to, "");  // Initialize as empty
            const_T[val].line_number = yylineno;
            const_T[val].exist = 1;
            return;
        }

        for (int i = val + 1; i != val; i = (i + 1) % 1000) {
            if (const_T[i].exist == 0) {
                strcpy(const_T[i].constant_name, name);
                strcpy(const_T[i].constant_type, type);
                strcpy(const_T[i].assigned_to, "");  // Initialize as empty
                const_T[i].line_number = yylineno;
                const_T[i].exist = 1;
                break;
            }
        }
    }
}

// Update the variable name for a constant
void update_const_table_variable(char *constant_value, char *variable_name) {
    unsigned long temp_val = hash((unsigned char *)constant_value);
    int val = temp_val % 1000;

    // Search for the constant and update its assigned_to field
    if (const_T[val].exist != 0 && strcmp(const_T[val].constant_name, constant_value) == 0) {
        strcpy(const_T[val].assigned_to, variable_name);
        return;
    } else {
        for (int i = val + 1; i != val; i = (i + 1) % 1000) {
            if (const_T[i].exist != 0 && strcmp(const_T[i].constant_name, constant_value) == 0) {
                strcpy(const_T[i].assigned_to, variable_name);
                return;
            }
        }
    }
}

void printConstantTable() {
    printf("%-50s | %-20s | %-15s | %-12s\n", "VALUE", "TYPE", "VARIABLE NAME", "LINE NUMBER");
    printf("%s\n", "-------------------------------------------------------------------------------------------------------");

    for (int i = 0; i < 1000; ++i) {
        if (const_T[i].exist == 0) {
            continue;
        }
        printf("%-50s | %-20s | %-15s | %-12d\n", 
               const_T[i].constant_name, 
               const_T[i].constant_type,
               const_T[i].assigned_to[0] != '\0' ? const_T[i].assigned_to : "-",
               const_T[i].line_number);
    }
}

int search_SymbolTable(char *str) {
    unsigned long temp_val = hash((unsigned char *)str);
    int val = temp_val % 1000;

    if (sym_T[val].exist == 0) {
        return 0;
    } else if (strcmp(sym_T[val].symbol_name, str) == 0) {
        sym_T[val].line_number[sym_T[val].last_line_index++] = yylineno;
        return 1;
    } else {
        for (int i = val + 1; i != val; i = (i + 1) % 1000) {
            if (strcmp(sym_T[i].symbol_name, str) == 0) {
                sym_T[i].line_number[sym_T[i].last_line_index++] = yylineno;
                return 1;
            }
        }
        return 0;
    }
}

void insert_symbol_table(char *name, char *class) {
    if (search_SymbolTable(name)) {
        return;
    } else {
        unsigned long temp_val = hash((unsigned char *)name);
        int val = temp_val % 1000;

        if (sym_T[val].exist == 0) {
            strcpy(sym_T[val].symbol_name, name);
            strcpy(sym_T[val].class, class);

            for(int i=0 ; i<100 ; i++) sym_T[val].line_number[i] = -1;

            sym_T[val].line_number[0] = yylineno; 
            sym_T[val].last_line_index = 1;
            sym_T[val].nesting_level = nesting_level;  // Store current nesting level
            sym_T[val].procedure_definition_flag = 0;  // Initialize procedure flag
            sym_T[val].boundaries_list[0] = '\0';     // Initialize boundaries as empty

            sym_T[val].exist = 1;
            return;
        }

        for (int i = val + 1; i != val; i = (i + 1) % 1000) {
            if (sym_T[i].exist == 0) {
                strcpy(sym_T[i].symbol_name, name);
                strcpy(sym_T[i].class, class);

                for(int j=0 ; j<100 ; j++) sym_T[i].line_number[j] = -1;

                sym_T[i].line_number[0] = yylineno; 
                sym_T[i].last_line_index = 1;
                sym_T[i].nesting_level = nesting_level;  // Store current nesting level
                sym_T[i].procedure_definition_flag = 0;  // Initialize procedure flag
                sym_T[i].boundaries_list[0] = '\0';     // Initialize boundaries as empty

                sym_T[i].exist = 1;
                break;
            }
        }
    }
}

void insert_symbol_table_type(char *str1, char *str2) {
    for (int i = 0; i < 1000; i++) {
        if (strcmp(sym_T[i].symbol_name, str1) == 0) {
            strcpy(sym_T[i].symbol_type, str2);
        }
    }
}

void insert_symbol_table_value(char *str1, char *str2) {
    for (int i = 0; i < 1000; i++) {
        if (strcmp(sym_T[i].symbol_name, str1) == 0) {
            strcpy(sym_T[i].value, str2);
        }
    }
}

unsigned long hash(unsigned char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; 
    }
    return hash;
}

void insert_symbol_table_arraydim(char *str1, char *dim) {
    for (int i = 0; i < 1000; i++) {
        if (strcmp(sym_T[i].symbol_name, str1) == 0) {
            strcpy(sym_T[i].array_dimensions, dim);
        }
    }
}

void insert_symbol_table_funcparam(char *str1, char *param) {
    for (int i = 0; i < 1000; i++) {
        if (strcmp(sym_T[i].symbol_name, str1) == 0) {
            strcat(sym_T[i].parameters, " ");
            strcat(sym_T[i].parameters, param);
        }
    }
}

void insert_symbol_table_line(char *str1, int line) {
    for (int i = 0; i < 1000; i++) {
        if (strcmp(sym_T[i].symbol_name, str1) == 0) {
            
            sym_T[i].line_number[sym_T[i].last_line_index] = line;
        }
    }
}

void insert_symbol_table_boundaries(char *str1, char *bounds) {
    for (int i = 0; i < 1000; i++) {
        if (strcmp(sym_T[i].symbol_name, str1) == 0) {
            strcpy(sym_T[i].boundaries_list, bounds);
        }
    }
}

void set_procedure_definition_flag(char *str1, int flag) {
    for (int i = 0; i < 1000; i++) {
        if (strcmp(sym_T[i].symbol_name, str1) == 0) {
            sym_T[i].procedure_definition_flag = flag;
        }
    }
}


#include <stdio.h>

void printSeparator() {
    printf("+------------+--------------------+------------+------------+------------+------------+------------+--------+----------------------------------------------------+--------+\n");
}


void printSymbolTable() {
    printSeparator();
    printf("| %-10s | %-18s | %-10s | %-10s | %-10s | %-10s | %-10s | %-6s | %-50s | %-6s |\n",
           "SYMBOL", "CLASS", "TYPE", "VALUE", "DIMENSIONS", "PARAMETERS", "BOUNDARIES", "PROC", "LINE NO", "NESTING");
    printSeparator();

    for (int i = 0; i < 1000; ++i) {
        if (sym_T[i].symbol_name[0] == '\0') {
            continue;  // Skip empty entries
        }

        // Build line numbers string
        char line_numbers[200] = "";
        char temp[20];
        for (int j = 0; j < sym_T[i].last_line_index; j++) {
            sprintf(temp, "%d", sym_T[i].line_number[j]);
            strcat(line_numbers, temp);
            if (j < sym_T[i].last_line_index - 1) {
                strcat(line_numbers, ",");
            }
        }

        printf("| %-10s | %-18s | %-10s | %-10s | %-10s | %-10s | %-10s | %-6d | %-50s | %-6d |\n",
               sym_T[i].symbol_name, sym_T[i].class, sym_T[i].symbol_type, sym_T[i].value,
               sym_T[i].array_dimensions, sym_T[i].parameters, sym_T[i].boundaries_list, 
               sym_T[i].procedure_definition_flag, line_numbers, sym_T[i].nesting_level);
    }
    printSeparator();
}

