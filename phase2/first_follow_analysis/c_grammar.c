#include "grammar.h"

// Initialize the C subset grammar based on our yacc_code.y
void init_c_grammar(Grammar* grammar) {
    init_grammar(grammar);
    
    // Add terminals (tokens)
    add_terminal(grammar, "INT");
    add_terminal(grammar, "CHAR");
    add_terminal(grammar, "FLOAT");
    add_terminal(grammar, "DOUBLE");
    add_terminal(grammar, "LONG");
    add_terminal(grammar, "SHORT");
    add_terminal(grammar, "SIGNED");
    add_terminal(grammar, "UNSIGNED");
    add_terminal(grammar, "VOID");
    add_terminal(grammar, "STRUCT");
    add_terminal(grammar, "RETURN");
    add_terminal(grammar, "IF");
    add_terminal(grammar, "ELSE");
    add_terminal(grammar, "WHILE");
    add_terminal(grammar, "FOR");
    add_terminal(grammar, "DO");
    add_terminal(grammar, "BREAK");
    add_terminal(grammar, "CONTINUE");
    add_terminal(grammar, "GOTO");
    add_terminal(grammar, "SWITCH");
    add_terminal(grammar, "CASE");
    add_terminal(grammar, "DEFAULT");
    add_terminal(grammar, "identifier");
    add_terminal(grammar, "integer_constant");
    add_terminal(grammar, "float_constant");
    add_terminal(grammar, "character_constant");
    add_terminal(grammar, "string_constant");
    add_terminal(grammar, "+");
    add_terminal(grammar, "-");
    add_terminal(grammar, "*");
    add_terminal(grammar, "/");
    add_terminal(grammar, "%");
    add_terminal(grammar, "<");
    add_terminal(grammar, ">");
    add_terminal(grammar, "=");
    add_terminal(grammar, "!");
    add_terminal(grammar, "&");
    add_terminal(grammar, "^");
    add_terminal(grammar, "(");
    add_terminal(grammar, ")");
    add_terminal(grammar, "[");
    add_terminal(grammar, "]");
    add_terminal(grammar, "{");
    add_terminal(grammar, "}");
    add_terminal(grammar, ";");
    add_terminal(grammar, ",");
    add_terminal(grammar, ".");
    add_terminal(grammar, "OR_OR");
    add_terminal(grammar, "AND_AND");
    add_terminal(grammar, "EQUAL");
    add_terminal(grammar, "NOT_EQUAL");
    add_terminal(grammar, "LESS_EQUAL");
    add_terminal(grammar, "GREAT_EQUAL");
    add_terminal(grammar, "INCREMENT");
    add_terminal(grammar, "DECREMENT");
    add_terminal(grammar, "ADD_EQUAL");
    add_terminal(grammar, "SUBTRACT_EQUAL");
    add_terminal(grammar, "MULTIPLY_EQUAL");
    add_terminal(grammar, "DIVIDE_EQUAL");
    add_terminal(grammar, "MOD_EQUAL");
    add_terminal(grammar, "$");  // End marker
    
    // Add non-terminals
    add_non_terminal(grammar, "begin_parse");
    add_non_terminal(grammar, "declarations");
    add_non_terminal(grammar, "declaration");
    add_non_terminal(grammar, "variable_dec");
    add_non_terminal(grammar, "function_dec");
    add_non_terminal(grammar, "structure_dec");
    add_non_terminal(grammar, "structure_content");
    add_non_terminal(grammar, "structure_initialize");
    add_non_terminal(grammar, "variables");
    add_non_terminal(grammar, "multiple_variables");
    add_non_terminal(grammar, "identifier_name");
    add_non_terminal(grammar, "extended_identifier");
    add_non_terminal(grammar, "array_identifier");
    add_non_terminal(grammar, "array_dims");
    add_non_terminal(grammar, "initilization");
    add_non_terminal(grammar, "string_initilization");
    add_non_terminal(grammar, "array_initialization");
    add_non_terminal(grammar, "array_values");
    add_non_terminal(grammar, "multiple_array_values");
    add_non_terminal(grammar, "datatype");
    add_non_terminal(grammar, "unsigned_grammar");
    add_non_terminal(grammar, "signed_grammar");
    add_non_terminal(grammar, "long_grammar");
    add_non_terminal(grammar, "short_grammar");
    add_non_terminal(grammar, "function_datatype");
    add_non_terminal(grammar, "function_parameters");
    add_non_terminal(grammar, "parameters");
    add_non_terminal(grammar, "all_parameter_identifiers");
    add_non_terminal(grammar, "multiple_parameters");
    add_non_terminal(grammar, "parameter_identifier");
    add_non_terminal(grammar, "extended_parameter");
    add_non_terminal(grammar, "statement");
    add_non_terminal(grammar, "multiple_statement");
    add_non_terminal(grammar, "statments");
    add_non_terminal(grammar, "expression_statment");
    add_non_terminal(grammar, "conditional_statements");
    add_non_terminal(grammar, "extended_conditional_statements");
    add_non_terminal(grammar, "iterative_statements");
    add_non_terminal(grammar, "for_initialization");
    add_non_terminal(grammar, "return_statement");
    add_non_terminal(grammar, "return_suffix");
    add_non_terminal(grammar, "break_statement");
    add_non_terminal(grammar, "expression");
    add_non_terminal(grammar, "expressions");
    add_non_terminal(grammar, "simple_expression");
    add_non_terminal(grammar, "simple_expression_breakup");
    add_non_terminal(grammar, "and_expression");
    add_non_terminal(grammar, "and_expression_breakup");
    add_non_terminal(grammar, "unary_relation_expression");
    add_non_terminal(grammar, "regular_expression");
    add_non_terminal(grammar, "regular_expression_breakup");
    add_non_terminal(grammar, "relational_operators");
    add_non_terminal(grammar, "sum_expression");
    add_non_terminal(grammar, "sum_operators");
    add_non_terminal(grammar, "term");
    add_non_terminal(grammar, "multiply_operators");
    add_non_terminal(grammar, "factor");
    add_non_terminal(grammar, "iden");
    add_non_terminal(grammar, "extended_iden");
    add_non_terminal(grammar, "func");
    add_non_terminal(grammar, "func_call");
    add_non_terminal(grammar, "arguments");
    add_non_terminal(grammar, "arguments_list");
    add_non_terminal(grammar, "extended_arguments");
    add_non_terminal(grammar, "constant");
    
    // Set start symbol
    set_start_symbol(grammar, "begin_parse");
    
    char rhs[MAX_RULE_LENGTH][MAX_SYMBOL_LENGTH];
    
    // Begin parsing rules
    // begin_parse → declarations
    strcpy(rhs[0], "declarations");
    add_rule(grammar, "begin_parse", rhs, 1);
    
    // declarations → declaration declarations | ε
    strcpy(rhs[0], "declaration");
    strcpy(rhs[1], "declarations");
    add_rule(grammar, "declarations", rhs, 2);
    
    // Empty rule for declarations
    add_rule(grammar, "declarations", NULL, 0);
    
    // declaration → variable_dec | function_dec | structure_dec | error ;
    strcpy(rhs[0], "variable_dec");
    add_rule(grammar, "declaration", rhs, 1);
    
    strcpy(rhs[0], "function_dec");
    add_rule(grammar, "declaration", rhs, 1);
    
    strcpy(rhs[0], "structure_dec");
    add_rule(grammar, "declaration", rhs, 1);
    
    // structure_dec → STRUCT identifier '{' structure_content '}' ';'
    strcpy(rhs[0], "STRUCT");
    strcpy(rhs[1], "identifier");
    strcpy(rhs[2], "{");
    strcpy(rhs[3], "structure_content");
    strcpy(rhs[4], "}");
    strcpy(rhs[5], ";");
    add_rule(grammar, "structure_dec", rhs, 6);
    
    // structure_content → variable_dec structure_content | ε
    strcpy(rhs[0], "variable_dec");
    strcpy(rhs[1], "structure_content");
    add_rule(grammar, "structure_content", rhs, 2);
    
    // Empty rule for structure_content
    add_rule(grammar, "structure_content", NULL, 0);
    
    // variable_dec → datatype variables ';' | structure_initialize
    strcpy(rhs[0], "datatype");
    strcpy(rhs[1], "variables");
    strcpy(rhs[2], ";");
    add_rule(grammar, "variable_dec", rhs, 3);
    
    strcpy(rhs[0], "structure_initialize");
    add_rule(grammar, "variable_dec", rhs, 1);
    
    // structure_initialize → STRUCT identifier variables
    strcpy(rhs[0], "STRUCT");
    strcpy(rhs[1], "identifier");
    strcpy(rhs[2], "variables");
    add_rule(grammar, "structure_initialize", rhs, 3);
    
    // variables → identifier_name multiple_variables
    strcpy(rhs[0], "identifier_name");
    strcpy(rhs[1], "multiple_variables");
    add_rule(grammar, "variables", rhs, 2);
    
    // multiple_variables → ',' variables | ε
    strcpy(rhs[0], ",");
    strcpy(rhs[1], "variables");
    add_rule(grammar, "multiple_variables", rhs, 2);
    
    // Empty rule for multiple_variables
    add_rule(grammar, "multiple_variables", NULL, 0);
    
    // identifier_name → identifier extended_identifier
    strcpy(rhs[0], "identifier");
    strcpy(rhs[1], "extended_identifier");
    add_rule(grammar, "identifier_name", rhs, 2);
    
    // extended_identifier → array_identifier | '=' expression
    strcpy(rhs[0], "array_identifier");
    add_rule(grammar, "extended_identifier", rhs, 1);
    
    strcpy(rhs[0], "=");
    strcpy(rhs[1], "expression");
    add_rule(grammar, "extended_identifier", rhs, 2);
    
    // array_identifier → '[' array_dims | ε
    strcpy(rhs[0], "[");
    strcpy(rhs[1], "array_dims");
    add_rule(grammar, "array_identifier", rhs, 2);
    
    // Empty rule for array_identifier
    add_rule(grammar, "array_identifier", NULL, 0);
    
    // array_dims → integer_constant ']' initilization | ']' string_initilization
    strcpy(rhs[0], "integer_constant");
    strcpy(rhs[1], "]");
    strcpy(rhs[2], "initilization");
    add_rule(grammar, "array_dims", rhs, 3);
    
    strcpy(rhs[0], "]");
    strcpy(rhs[1], "string_initilization");
    add_rule(grammar, "array_dims", rhs, 2);
    
    // initilization → string_initilization | array_initialization | ε
    strcpy(rhs[0], "string_initilization");
    add_rule(grammar, "initilization", rhs, 1);
    
    strcpy(rhs[0], "array_initialization");
    add_rule(grammar, "initilization", rhs, 1);
    
    // Empty rule for initilization
    add_rule(grammar, "initilization", NULL, 0);
    
    // string_initilization → '=' string_constant
    strcpy(rhs[0], "=");
    strcpy(rhs[1], "string_constant");
    add_rule(grammar, "string_initilization", rhs, 2);
    
    // array_initialization → '=' '{' array_values '}'
    strcpy(rhs[0], "=");
    strcpy(rhs[1], "{");
    strcpy(rhs[2], "array_values");
    strcpy(rhs[3], "}");
    add_rule(grammar, "array_initialization", rhs, 4);
    
    // array_values → integer_constant multiple_array_values
    strcpy(rhs[0], "integer_constant");
    strcpy(rhs[1], "multiple_array_values");
    add_rule(grammar, "array_values", rhs, 2);
    
    // multiple_array_values → ',' array_values | ε
    strcpy(rhs[0], ",");
    strcpy(rhs[1], "array_values");
    add_rule(grammar, "multiple_array_values", rhs, 2);
    
    // Empty rule for multiple_array_values
    add_rule(grammar, "multiple_array_values", NULL, 0);
    
    // datatype rules
    // datatype → INT | CHAR | FLOAT | DOUBLE | LONG long_grammar | SHORT short_grammar | UNSIGNED unsigned_grammar | SIGNED signed_grammar | VOID
    strcpy(rhs[0], "INT");
    add_rule(grammar, "datatype", rhs, 1);
    
    strcpy(rhs[0], "CHAR");
    add_rule(grammar, "datatype", rhs, 1);
    
    strcpy(rhs[0], "FLOAT");
    add_rule(grammar, "datatype", rhs, 1);
    
    strcpy(rhs[0], "DOUBLE");
    add_rule(grammar, "datatype", rhs, 1);
    
    strcpy(rhs[0], "LONG");
    strcpy(rhs[1], "long_grammar");
    add_rule(grammar, "datatype", rhs, 2);
    
    strcpy(rhs[0], "SHORT");
    strcpy(rhs[1], "short_grammar");
    add_rule(grammar, "datatype", rhs, 2);
    
    strcpy(rhs[0], "UNSIGNED");
    strcpy(rhs[1], "unsigned_grammar");
    add_rule(grammar, "datatype", rhs, 2);
    
    strcpy(rhs[0], "SIGNED");
    strcpy(rhs[1], "signed_grammar");
    add_rule(grammar, "datatype", rhs, 2);
    
    strcpy(rhs[0], "VOID");
    add_rule(grammar, "datatype", rhs, 1);
    
    // unsigned_grammar → INT | LONG long_grammar | SHORT short_grammar | ε
    strcpy(rhs[0], "INT");
    add_rule(grammar, "unsigned_grammar", rhs, 1);
    
    strcpy(rhs[0], "LONG");
    strcpy(rhs[1], "long_grammar");
    add_rule(grammar, "unsigned_grammar", rhs, 2);
    
    strcpy(rhs[0], "SHORT");
    strcpy(rhs[1], "short_grammar");
    add_rule(grammar, "unsigned_grammar", rhs, 2);
    
    // Empty rule for unsigned_grammar
    add_rule(grammar, "unsigned_grammar", NULL, 0);
    
    // signed_grammar → INT | LONG long_grammar | SHORT short_grammar | ε
    strcpy(rhs[0], "INT");
    add_rule(grammar, "signed_grammar", rhs, 1);
    
    strcpy(rhs[0], "LONG");
    strcpy(rhs[1], "long_grammar");
    add_rule(grammar, "signed_grammar", rhs, 2);
    
    strcpy(rhs[0], "SHORT");
    strcpy(rhs[1], "short_grammar");
    add_rule(grammar, "signed_grammar", rhs, 2);
    
    // Empty rule for signed_grammar
    add_rule(grammar, "signed_grammar", NULL, 0);
    
    // long_grammar → INT | ε
    strcpy(rhs[0], "INT");
    add_rule(grammar, "long_grammar", rhs, 1);
    
    // Empty rule for long_grammar
    add_rule(grammar, "long_grammar", NULL, 0);
    
    // short_grammar → INT | ε
    strcpy(rhs[0], "INT");
    add_rule(grammar, "short_grammar", rhs, 1);
    
    // Empty rule for short_grammar
    add_rule(grammar, "short_grammar", NULL, 0);
    
    // function_dec → function_datatype function_parameters
    strcpy(rhs[0], "function_datatype");
    strcpy(rhs[1], "function_parameters");
    add_rule(grammar, "function_dec", rhs, 2);
    
    // function_datatype → datatype identifier '('
    strcpy(rhs[0], "datatype");
    strcpy(rhs[1], "identifier");
    strcpy(rhs[2], "(");
    add_rule(grammar, "function_datatype", rhs, 3);
    
    // function_parameters → parameters ')' statement
    strcpy(rhs[0], "parameters");
    strcpy(rhs[1], ")");
    strcpy(rhs[2], "statement");
    add_rule(grammar, "function_parameters", rhs, 3);
    
    // parameters → datatype all_parameter_identifiers | ε
    strcpy(rhs[0], "datatype");
    strcpy(rhs[1], "all_parameter_identifiers");
    add_rule(grammar, "parameters", rhs, 2);
    
    // Empty rule for parameters
    add_rule(grammar, "parameters", NULL, 0);
    
    // all_parameter_identifiers → parameter_identifier multiple_parameters
    strcpy(rhs[0], "parameter_identifier");
    strcpy(rhs[1], "multiple_parameters");
    add_rule(grammar, "all_parameter_identifiers", rhs, 2);
    
    // multiple_parameters → ',' parameters | ε
    strcpy(rhs[0], ",");
    strcpy(rhs[1], "parameters");
    add_rule(grammar, "multiple_parameters", rhs, 2);
    
    // Empty rule for multiple_parameters
    add_rule(grammar, "multiple_parameters", NULL, 0);
    
    // parameter_identifier → identifier extended_parameter
    strcpy(rhs[0], "identifier");
    strcpy(rhs[1], "extended_parameter");
    add_rule(grammar, "parameter_identifier", rhs, 2);
    
    // extended_parameter → '[' ']' | ε
    strcpy(rhs[0], "[");
    strcpy(rhs[1], "]");
    add_rule(grammar, "extended_parameter", rhs, 2);
    
    // Empty rule for extended_parameter
    add_rule(grammar, "extended_parameter", NULL, 0);
    
    // statement → expression_statment | multiple_statement | conditional_statements | iterative_statements | return_statement | break_statement | variable_dec
    strcpy(rhs[0], "expression_statment");
    add_rule(grammar, "statement", rhs, 1);
    
    strcpy(rhs[0], "multiple_statement");
    add_rule(grammar, "statement", rhs, 1);
    
    strcpy(rhs[0], "conditional_statements");
    add_rule(grammar, "statement", rhs, 1);
    
    strcpy(rhs[0], "iterative_statements");
    add_rule(grammar, "statement", rhs, 1);
    
    strcpy(rhs[0], "return_statement");
    add_rule(grammar, "statement", rhs, 1);
    
    strcpy(rhs[0], "break_statement");
    add_rule(grammar, "statement", rhs, 1);
    
    strcpy(rhs[0], "variable_dec");
    add_rule(grammar, "statement", rhs, 1);
    
    // multiple_statement → '{' statments '}'
    strcpy(rhs[0], "{");
    strcpy(rhs[1], "statments");
    strcpy(rhs[2], "}");
    add_rule(grammar, "multiple_statement", rhs, 3);
    
    // statments → statement statments | ε
    strcpy(rhs[0], "statement");
    strcpy(rhs[1], "statments");
    add_rule(grammar, "statments", rhs, 2);
    
    // Empty rule for statments
    add_rule(grammar, "statments", NULL, 0);
    
    // expression_statment → expression ';' | ';'
    strcpy(rhs[0], "expression");
    strcpy(rhs[1], ";");
    add_rule(grammar, "expression_statment", rhs, 2);
    
    strcpy(rhs[0], ";");
    add_rule(grammar, "expression_statment", rhs, 1);
    
    // conditional_statements → IF '(' simple_expression ')' statement extended_conditional_statements
    strcpy(rhs[0], "IF");
    strcpy(rhs[1], "(");
    strcpy(rhs[2], "simple_expression");
    strcpy(rhs[3], ")");
    strcpy(rhs[4], "statement");
    strcpy(rhs[5], "extended_conditional_statements");
    add_rule(grammar, "conditional_statements", rhs, 6);
    
    // extended_conditional_statements → ELSE statement | ε
    strcpy(rhs[0], "ELSE");
    strcpy(rhs[1], "statement");
    add_rule(grammar, "extended_conditional_statements", rhs, 2);
    
    // Empty rule for extended_conditional_statements
    add_rule(grammar, "extended_conditional_statements", NULL, 0);
    
    // iterative_statements → WHILE '(' simple_expression ')' statement | FOR '(' for_initialization simple_expression ';' expression ')' statement | DO statement WHILE '(' simple_expression ')' ';'
    strcpy(rhs[0], "WHILE");
    strcpy(rhs[1], "(");
    strcpy(rhs[2], "simple_expression");
    strcpy(rhs[3], ")");
    strcpy(rhs[4], "statement");
    add_rule(grammar, "iterative_statements", rhs, 5);
    
    strcpy(rhs[0], "FOR");
    strcpy(rhs[1], "(");
    strcpy(rhs[2], "for_initialization");
    strcpy(rhs[3], "simple_expression");
    strcpy(rhs[4], ";");
    strcpy(rhs[5], "expression");
    strcpy(rhs[6], ")");
    strcpy(rhs[7], "statement");
    add_rule(grammar, "iterative_statements", rhs, 8);
    
    strcpy(rhs[0], "DO");
    strcpy(rhs[1], "statement");
    strcpy(rhs[2], "WHILE");
    strcpy(rhs[3], "(");
    strcpy(rhs[4], "simple_expression");
    strcpy(rhs[5], ")");
    strcpy(rhs[6], ";");
    add_rule(grammar, "iterative_statements", rhs, 7);
    
    // for_initialization → variable_dec | expression ';' | ';'
    strcpy(rhs[0], "variable_dec");
    add_rule(grammar, "for_initialization", rhs, 1);
    
    strcpy(rhs[0], "expression");
    strcpy(rhs[1], ";");
    add_rule(grammar, "for_initialization", rhs, 2);
    
    strcpy(rhs[0], ";");
    add_rule(grammar, "for_initialization", rhs, 1);
    
    // return_statement → RETURN return_suffix
    strcpy(rhs[0], "RETURN");
    strcpy(rhs[1], "return_suffix");
    add_rule(grammar, "return_statement", rhs, 2);
    
    // return_suffix → ';' | expression ';'
    strcpy(rhs[0], ";");
    add_rule(grammar, "return_suffix", rhs, 1);
    
    strcpy(rhs[0], "expression");
    strcpy(rhs[1], ";");
    add_rule(grammar, "return_suffix", rhs, 2);
    
    // break_statement → BREAK ';'
    strcpy(rhs[0], "BREAK");
    strcpy(rhs[1], ";");
    add_rule(grammar, "break_statement", rhs, 2);
    
    // expression → iden expressions | simple_expression
    strcpy(rhs[0], "iden");
    strcpy(rhs[1], "expressions");
    add_rule(grammar, "expression", rhs, 2);
    
    strcpy(rhs[0], "simple_expression");
    add_rule(grammar, "expression", rhs, 1);
    
    // expressions → '=' expression | ADD_EQUAL expression | SUBTRACT_EQUAL expression | MULTIPLY_EQUAL expression | DIVIDE_EQUAL expression | MOD_EQUAL expression | INCREMENT | DECREMENT
    strcpy(rhs[0], "=");
    strcpy(rhs[1], "expression");
    add_rule(grammar, "expressions", rhs, 2);
    
    strcpy(rhs[0], "ADD_EQUAL");
    strcpy(rhs[1], "expression");
    add_rule(grammar, "expressions", rhs, 2);
    
    strcpy(rhs[0], "SUBTRACT_EQUAL");
    strcpy(rhs[1], "expression");
    add_rule(grammar, "expressions", rhs, 2);
    
    strcpy(rhs[0], "MULTIPLY_EQUAL");
    strcpy(rhs[1], "expression");
    add_rule(grammar, "expressions", rhs, 2);
    
    strcpy(rhs[0], "DIVIDE_EQUAL");
    strcpy(rhs[1], "expression");
    add_rule(grammar, "expressions", rhs, 2);
    
    strcpy(rhs[0], "MOD_EQUAL");
    strcpy(rhs[1], "expression");
    add_rule(grammar, "expressions", rhs, 2);
    
    strcpy(rhs[0], "INCREMENT");
    add_rule(grammar, "expressions", rhs, 1);
    
    strcpy(rhs[0], "DECREMENT");
    add_rule(grammar, "expressions", rhs, 1);
    
    // simple_expression → and_expression simple_expression_breakup
    strcpy(rhs[0], "and_expression");
    strcpy(rhs[1], "simple_expression_breakup");
    add_rule(grammar, "simple_expression", rhs, 2);
    
    // simple_expression_breakup → OR_OR and_expression simple_expression_breakup | ε
    strcpy(rhs[0], "OR_OR");
    strcpy(rhs[1], "and_expression");
    strcpy(rhs[2], "simple_expression_breakup");
    add_rule(grammar, "simple_expression_breakup", rhs, 3);
    
    // Empty rule for simple_expression_breakup
    add_rule(grammar, "simple_expression_breakup", NULL, 0);
    
    // and_expression → unary_relation_expression and_expression_breakup
    strcpy(rhs[0], "unary_relation_expression");
    strcpy(rhs[1], "and_expression_breakup");
    add_rule(grammar, "and_expression", rhs, 2);
    
    // and_expression_breakup → AND_AND unary_relation_expression and_expression_breakup | ε
    strcpy(rhs[0], "AND_AND");
    strcpy(rhs[1], "unary_relation_expression");
    strcpy(rhs[2], "and_expression_breakup");
    add_rule(grammar, "and_expression_breakup", rhs, 3);
    
    // Empty rule for and_expression_breakup
    add_rule(grammar, "and_expression_breakup", NULL, 0);
    
    // unary_relation_expression → NOT unary_relation_expression | regular_expression
    strcpy(rhs[0], "NOT");
    strcpy(rhs[1], "unary_relation_expression");
    add_rule(grammar, "unary_relation_expression", rhs, 2);
    
    strcpy(rhs[0], "regular_expression");
    add_rule(grammar, "unary_relation_expression", rhs, 1);
    
    // regular_expression → sum_expression regular_expression_breakup
    strcpy(rhs[0], "sum_expression");
    strcpy(rhs[1], "regular_expression_breakup");
    add_rule(grammar, "regular_expression", rhs, 2);
    
    // regular_expression_breakup → relational_operators sum_expression | ε
    strcpy(rhs[0], "relational_operators");
    strcpy(rhs[1], "sum_expression");
    add_rule(grammar, "regular_expression_breakup", rhs, 2);
    
    // Empty rule for regular_expression_breakup
    add_rule(grammar, "regular_expression_breakup", NULL, 0);
    
    // relational_operators → GREAT_EQUAL | LESS_EQUAL | GREAT | LESS | EQUAL | NOT_EQUAL
    strcpy(rhs[0], "GREAT_EQUAL");
    add_rule(grammar, "relational_operators", rhs, 1);
    
    strcpy(rhs[0], "LESS_EQUAL");
    add_rule(grammar, "relational_operators", rhs, 1);
    
    strcpy(rhs[0], "GREAT");
    add_rule(grammar, "relational_operators", rhs, 1);
    
    strcpy(rhs[0], "LESS");
    add_rule(grammar, "relational_operators", rhs, 1);
    
    strcpy(rhs[0], "EQUAL");
    add_rule(grammar, "relational_operators", rhs, 1);
    
    strcpy(rhs[0], "NOT_EQUAL");
    add_rule(grammar, "relational_operators", rhs, 1);
    
    // sum_expression → sum_expression sum_operators term | term
    strcpy(rhs[0], "sum_expression");
    strcpy(rhs[1], "sum_operators");
    strcpy(rhs[2], "term");
    add_rule(grammar, "sum_expression", rhs, 3);
    
    strcpy(rhs[0], "term");
    add_rule(grammar, "sum_expression", rhs, 1);
    
    // sum_operators → '+' | '-'
    strcpy(rhs[0], "+");
    add_rule(grammar, "sum_operators", rhs, 1);
    
    strcpy(rhs[0], "-");
    add_rule(grammar, "sum_operators", rhs, 1);
    
    // term → term multiply_operators factor | factor
    strcpy(rhs[0], "term");
    strcpy(rhs[1], "multiply_operators");
    strcpy(rhs[2], "factor");
    add_rule(grammar, "term", rhs, 3);
    
    strcpy(rhs[0], "factor");
    add_rule(grammar, "term", rhs, 1);
    
    // multiply_operators → '*' | '/' | '%'
    strcpy(rhs[0], "*");
    add_rule(grammar, "multiply_operators", rhs, 1);
    
    strcpy(rhs[0], "/");
    add_rule(grammar, "multiply_operators", rhs, 1);
    
    strcpy(rhs[0], "%");
    add_rule(grammar, "multiply_operators", rhs, 1);
    
    // factor → func | iden
    strcpy(rhs[0], "func");
    add_rule(grammar, "factor", rhs, 1);
    
    strcpy(rhs[0], "iden");
    add_rule(grammar, "factor", rhs, 1);
    
    // iden → identifier | iden extended_iden
    strcpy(rhs[0], "identifier");
    add_rule(grammar, "iden", rhs, 1);
    
    strcpy(rhs[0], "iden");
    strcpy(rhs[1], "extended_iden");
    add_rule(grammar, "iden", rhs, 2);
    
    // extended_iden → '[' expression ']' | '.' identifier
    strcpy(rhs[0], "[");
    strcpy(rhs[1], "expression");
    strcpy(rhs[2], "]");
    add_rule(grammar, "extended_iden", rhs, 3);
    
    strcpy(rhs[0], ".");
    strcpy(rhs[1], "identifier");
    add_rule(grammar, "extended_iden", rhs, 2);
    
    // func → '(' expression ')' | func_call | constant
    strcpy(rhs[0], "(");
    strcpy(rhs[1], "expression");
    strcpy(rhs[2], ")");
    add_rule(grammar, "func", rhs, 3);
    
    strcpy(rhs[0], "func_call");
    add_rule(grammar, "func", rhs, 1);
    
    strcpy(rhs[0], "constant");
    add_rule(grammar, "func", rhs, 1);
    
    // func_call → identifier '(' arguments ')'
    strcpy(rhs[0], "identifier");
    strcpy(rhs[1], "(");
    strcpy(rhs[2], "arguments");
    strcpy(rhs[3], ")");
    add_rule(grammar, "func_call", rhs, 4);
    
    // arguments → arguments_list | ε
    strcpy(rhs[0], "arguments_list");
    add_rule(grammar, "arguments", rhs, 1);
    
    // Empty rule for arguments
    add_rule(grammar, "arguments", NULL, 0);
    
    // arguments_list → expression extended_arguments
    strcpy(rhs[0], "expression");
    strcpy(rhs[1], "extended_arguments");
    add_rule(grammar, "arguments_list", rhs, 2);
    
    // extended_arguments → ',' expression extended_arguments | ε
    strcpy(rhs[0], ",");
    strcpy(rhs[1], "expression");
    strcpy(rhs[2], "extended_arguments");
    add_rule(grammar, "extended_arguments", rhs, 3);
    
    // Empty rule for extended_arguments
    add_rule(grammar, "extended_arguments", NULL, 0);
    
    // constant → integer_constant | string_constant | float_constant | character_constant
    strcpy(rhs[0], "integer_constant");
    add_rule(grammar, "constant", rhs, 1);
    
    strcpy(rhs[0], "string_constant");
    add_rule(grammar, "constant", rhs, 1);
    
    strcpy(rhs[0], "float_constant");
    add_rule(grammar, "constant", rhs, 1);
    
    strcpy(rhs[0], "character_constant");
    add_rule(grammar, "constant", rhs, 1);
}

int main() {
    Grammar grammar;
    Sets sets;
    
    // Initialize the grammar
    init_c_grammar(&grammar);
    
    printf("C Subset Grammar Analysis\n");
    printf("=========================\n\n");
    
    // Print grammar
    print_grammar(&grammar);
    
    // Compute and print FIRST sets
    compute_first_sets(&grammar, &sets);
    print_first_sets(&grammar, &sets);
    
    // Compute and print FOLLOW sets
    compute_follow_sets(&grammar, &sets);
    print_follow_sets(&grammar, &sets);
    
    return 0;
}