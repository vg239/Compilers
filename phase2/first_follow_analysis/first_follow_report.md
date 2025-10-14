# First and Follow Sets for C Subset Grammar

This document contains the First and Follow sets for each non-terminal in the grammar of our C subset language parser.

## Grammar Overview

Our grammar is a subset of the C language, supporting:
- Variable declarations (with all basic types)
- Function definitions
- Structures
- Arrays
- Expressions with operator precedence
- Control flow statements
- Assignments

## First Sets

The FIRST set of a grammar symbol X is the set of terminals that can appear as the first symbol in any string derived from X.

## First Sets

| Non-Terminal | First Set |
|-------------|-----------|
| begin_parse | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , ε  |
| declarations | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , ε  |
| declaration | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID   |
| variable_dec | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , STRUCT   |
| function_dec | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID   |
| structure_dec | STRUCT   |
| structure_content | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , STRUCT , ε  |
| structure_initialize | STRUCT   |
| variables | identifier   |
| multiple_variables | , , ε  |
| identifier_name | identifier   |
| extended_identifier | = , [ , ε  |
| array_identifier | [ , ε  |
| array_dims | integer_constant , ]   |
| initilization | = , ε  |
| string_initilization | =   |
| array_initialization | =   |
| array_values | integer_constant   |
| multiple_array_values | , , ε  |
| datatype | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID   |
| unsigned_grammar | INT , LONG , SHORT , ε  |
| signed_grammar | INT , LONG , SHORT , ε  |
| long_grammar | INT , ε  |
| short_grammar | INT , ε  |
| function_datatype | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID   |
| function_parameters | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , )   |
| parameters | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , ε  |
| all_parameter_identifiers | identifier   |
| multiple_parameters | , , ε  |
| parameter_identifier | identifier   |
| extended_parameter | [ , ε  |
| statement | ; ,  |
| multiple_statement |  |
| statments | ; ,  |
| expression_statment | ; , identifier , ( , integer_constant , string_constant , float_constant , character_constant   |
| conditional_statements | IF   |
| extended_conditional_statements | ε  |
| iterative_statements | WHILE , FOR , DO   |
| for_initialization | ; , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , STRUCT , identifier , ( , integer_constant , string_constant , float_constant , character_constant   |
| return_statement | RETURN   |
| return_suffix | ; , identifier , ( , integer_constant , string_constant , float_constant , character_constant   |
| break_statement | BREAK   |
| expression | identifier , ( , integer_constant , string_constant , float_constant , character_constant   |
| expressions | = , ADD_EQUAL , SUBTRACT_EQUAL , MULTIPLY_EQUAL , DIVIDE_EQUAL , MOD_EQUAL , INCREMENT , DECREMENT   |
| simple_expression | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| simple_expression_breakup | OR_OR , ε  |
| and_expression | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| and_expression_breakup | AND_AND , ε  |
| unary_relation_expression | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| regular_expression | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| regular_expression_breakup | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , ε  |
| relational_operators | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ε  |
| sum_expression | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| sum_operators | + , -   |
| term | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| multiply_operators | * , / , %   |
| factor | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| iden | identifier   |
| extended_iden | [ , .   |
| func | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| func_call | identifier   |
| arguments | identifier , ( , integer_constant , string_constant , float_constant , character_constant , ε  |
| arguments_list | identifier , ( , integer_constant , string_constant , float_constant , character_constant   |
| extended_arguments | , , ε  |
| constant | integer_constant , string_constant , float_constant , character_constant   |

## Follow Sets

| Non-Terminal | Follow Set |
|-------------|------------|
| begin_parse | $   |
| declarations | $   |
| declaration | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $   |
| variable_dec | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| function_dec | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $   |
| structure_dec | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $   |
| structure_content |  |
| structure_initialize | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| variables | ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| multiple_variables | ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| identifier_name | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| extended_identifier | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| array_identifier | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| array_dims | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| initilization | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| string_initilization | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| array_initialization | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| array_values |  |
| multiple_array_values |  |
| datatype | identifier   |
| unsigned_grammar | identifier   |
| signed_grammar | identifier   |
| long_grammar | identifier   |
| short_grammar | identifier   |
| function_datatype | INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , )   |
| function_parameters | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $   |
| parameters | )   |
| all_parameter_identifiers | )   |
| multiple_parameters | )   |
| parameter_identifier | , , )   |
| extended_parameter | , , )   |
| statement | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| multiple_statement | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| statments |  |
| expression_statment | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| conditional_statements | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| extended_conditional_statements | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| iterative_statements | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| for_initialization | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| return_statement | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| return_suffix | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| break_statement | STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ , ; ,  |
| expression | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| expressions | , , ; , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| simple_expression | ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| simple_expression_breakup | ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| and_expression | OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| and_expression_breakup | OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| unary_relation_expression | AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| regular_expression | AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| regular_expression_breakup | AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| relational_operators | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| sum_expression | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| sum_operators | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| term | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| multiply_operators | ( , identifier , integer_constant , string_constant , float_constant , character_constant   |
| factor | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| iden | = , ADD_EQUAL , SUBTRACT_EQUAL , MULTIPLY_EQUAL , DIVIDE_EQUAL , MOD_EQUAL , INCREMENT , DECREMENT , GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| extended_iden | = , ADD_EQUAL , SUBTRACT_EQUAL , MULTIPLY_EQUAL , DIVIDE_EQUAL , MOD_EQUAL , INCREMENT , DECREMENT , GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| func | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| func_call | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |
| arguments | )   |
| arguments_list | )   |
| extended_arguments | )   |
| constant | GREAT_EQUAL , LESS_EQUAL , EQUAL , NOT_EQUAL , ( , identifier , integer_constant , string_constant , float_constant , character_constant , AND_AND , OR_OR , ) , ; , , , STRUCT , INT , CHAR , FLOAT , DOUBLE , LONG , SHORT , UNSIGNED , SIGNED , VOID , $ ,  |

## Explanation of Key First and Follow Sets

### Important First Sets:

1. **begin_parse**: Contains the first tokens that can start a C program (INT, CHAR, FLOAT, STRUCT, etc.)
2. **declaration**: Contains the first tokens that can start a declaration (INT, FLOAT, STRUCT, etc.)
3. **expression**: Contains the first tokens that can start an expression (identifiers, constants, operators)

### Important Follow Sets:

1. **declaration**: Contains tokens that can follow declarations (primarily other declaration start tokens)
2. **statement**: Contains tokens that can follow statements (like other statements or closing braces)
3. **expression**: Contains tokens that can follow expressions (like semicolons, operators, etc.)

## Significance for Parsing

These First and Follow sets are used by the parser to make decisions about which grammar rule to apply when faced with multiple choices. They help ensure that the parser correctly interprets the structure of the source code and builds an accurate parse tree.

The absence of problematic overlaps between these sets indicates that our grammar is well-structured and suitable for predictive parsing.
