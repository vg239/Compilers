# C Subset Grammar Documentation

## Overview

This grammar defines a **bottom-up LALR(1) parser** for a **subset of the C programming language** using Yacc/Bison. It supports variable declarations, functions, structures, control flow statements, and expressions.

---

## Grammar Architecture

### Parser Type
- **LALR(1)** (Look-Ahead LR with 1 token lookahead)
- **Bottom-up parsing**: Shifts tokens and reduces by grammar rules
- **Deterministic**: At most 1 lookahead token to make parsing decisions

### Start Symbol
```yacc
%start begin_parse
```

The parser begins at `begin_parse` and attempts to recognize a complete C program.

---

## Major Grammar Sections

### 1. Top-Level Structure

#### `begin_parse` (Entry Point)
```yacc
begin_parse : declarations
```
- **Purpose**: Root of the parse tree
- **Accepts**: Zero or more declarations (the entire program)
- **Output**: Complete syntax tree for a C file

#### `declarations`
```yacc
declarations : declaration declarations
             | /* empty */
```
- **Purpose**: Sequence of declarations
- **Pattern**: Recursive rule that accumulates multiple declarations
- **Accepts**: Variables, functions, and structure declarations

#### `declaration`
```yacc
declaration : variable_dec
            | function_dec
            | structure_dec
```
- **Purpose**: Recognizes any top-level declaration
- **Supports**: Variables, functions, and struct definitions

---

### 2. Data Type System

#### `datatype`
```yacc
datatype : INT | CHAR | FLOAT | DOUBLE
         | LONG long_grammar
         | SHORT short_grammar
         | UNSIGNED unsigned_grammar
         | SIGNED signed_grammar
         | VOID
```

**Supported Types**:
- **Primitive**: `int`, `char`, `float`, `double`, `void`
- **Modifiers**: `long`, `short`, `signed`, `unsigned`
- **Combinations**: `long int`, `unsigned long`, `short int`, etc.

**Grammar Helpers**:
```yacc
unsigned_grammar : INT | LONG long_grammar | SHORT short_grammar | /* empty */
signed_grammar   : INT | LONG long_grammar | SHORT short_grammar | /* empty */
long_grammar     : INT | /* empty */
short_grammar    : INT | /* empty */
```

**Examples Accepted**:
```c
int x;                  // INT
unsigned long y;        // UNSIGNED LONG
short z;                // SHORT (implies int)
float pi;               // FLOAT
void func();            // VOID (functions only)
```

---

### 3. Variable Declarations

#### `variable_dec`
```yacc
variable_dec : datatype variables ';'
             | structure_initialize
```

**Actions**:
- Inserts variable type into symbol table
- Prints parsing progress: `"PARSED: Variable declaration of type 'TYPE'"`

#### `variables`
```yacc
variables : identifier_name multiple_variables

multiple_variables : ',' variables
                   | /* empty */
```

**Supports**:
```c
int x, y, z;           // Multiple variables
float arr[10];         // Arrays
char str[] = "hello";  // Initialized arrays
int *ptr;              // (Future: pointers)
```

#### `identifier_name`
```yacc
identifier_name : identifier { insert_type(); } extended_identifier

extended_identifier : array_identifier
                    | '=' expression
```

**Actions**:
- Inserts identifier into symbol table
- Associates type with identifier
- Prints: `"PARSED: Identifier 'NAME' with type 'TYPE'"`

---

### 4. Array Support

#### `array_identifier`
```yacc
array_identifier : '[' array_dims
                 | /* empty */

array_dims : integer_constant ']' initilization
           | ']' string_initilization
```

**Accepted Forms**:
```c
int arr[10];              // Fixed-size array
char str[] = "hello";     // String initialization (size inferred)
int matrix[5] = {1,2,3};  // Array with initializer
```

**Actions**:
- `insert_dimensions()`: Stores array size in symbol table
- Prints: `"PARSED: Array dimension [SIZE]"`

#### `array_initialization`
```yacc
array_initialization : '=' '{' array_values '}'

array_values : integer_constant multiple_array_values

multiple_array_values : ',' array_values
                      | /* empty */
```

**Example**:
```c
int arr[5] = {1, 2, 3, 4, 5};
```

---

### 5. Structure Declarations

#### `structure_dec`
```yacc
structure_dec : STRUCT identifier '{' structure_content '}' ';'

structure_content : variable_dec structure_content
                  | /* empty */
```

**Purpose**: Define custom structure types

**Example**:
```c
struct Point {
    int x;
    int y;
};
```

**Actions**:
- Inserts struct name into symbol table with type "STRUCT"
- Prints: `"PARSED: Structure declaration"`

#### `structure_initialize`
```yacc
structure_initialize : STRUCT identifier variables
```

**Purpose**: Declare variables of struct type

**Example**:
```c
struct Point p1, p2;
```

---

### 6. Function Declarations

#### `function_dec`
```yacc
function_dec : function_datatype function_parameters

function_datatype : datatype identifier '(' { strcpy(current_function, current_identifier); insert_type(); }

function_parameters : parameters ')' statement
```

**Structure**:
1. **Return type**: Any valid datatype
2. **Function name**: Identifier
3. **Parameters**: Zero or more typed parameters
4. **Body**: Statement block

**Example**:
```c
int add(int a, int b) {
    return a + b;
}

void print(char *msg) {
    // function body
}
```

**Actions**:
- Stores function name and return type in symbol table
- Prints: `"PARSED: Function 'NAME' with type 'TYPE'"`

#### `parameters`
```yacc
parameters : datatype all_parameter_identifiers
           | /* empty */

all_parameter_identifiers : parameter_identifier multiple_parameters

parameter_identifier : identifier { insert_parameters(); insert_type(); } extended_parameter

extended_parameter : '[' ']'    // Array parameter
                   | /* empty */
```

**Supported Parameters**:
```c
int func(int x, float y, char arr[])
```

**Actions**:
- `insert_parameters()`: Stores parameter names in function entry
- Prints: `"PARSED: Function parameter 'NAME'"`

---

### 7. Statements

#### `statement`
```yacc
statement : expression_statment
          | multiple_statement
          | conditional_statements
          | iterative_statements
          | return_statement
          | break_statement
          | variable_dec
```

**Supported Statement Types**:
1. Expression statements (assignments, function calls)
2. Block statements `{ ... }`
3. Conditional statements (`if`, `if-else`)
4. Loops (`while`, `for`, `do-while`)
5. Return statements
6. Break statements
7. Variable declarations (C99 style)

#### `multiple_statement`
```yacc
multiple_statement : '{' statments '}'

statments : statement statments
          | /* empty */
```

**Purpose**: Block scope with multiple statements

**Example**:
```c
{
    int x = 5;
    printf("%d", x);
    x++;
}
```

#### `expression_statment`
```yacc
expression_statment : expression ';'
                    | ';'    // Empty statement
```

**Examples**:
```c
x = 5;              // Assignment
func(a, b);         // Function call
;                   // Empty statement (valid in C)
```

---

### 8. Conditional Statements

#### `conditional_statements`
```yacc
conditional_statements : IF '(' simple_expression ')' statement extended_conditional_statements

extended_conditional_statements : ELSE statement
                                | /* empty */
```

**Supported Forms**:
```c
// Simple if
if (x > 0)
    printf("positive");

// If-else
if (x > 0)
    y = 1;
else
    y = -1;

// Nested if-else
if (x > 0)
    if (y > 0)
        z = 1;
    else
        z = 2;
```

**Actions**:
- Prints: `"PARSED: IF statement"`
- Handles **dangling else** (see shift_reduce.md)

**Precedence**:
```yacc
%nonassoc IF
%nonassoc ELSE
```

Ensures `else` binds to the nearest `if`.

---

### 9. Iterative Statements (Loops)

#### `iterative_statements`
```yacc
iterative_statements : WHILE '(' simple_expression ')' statement
                     | FOR '(' for_initialization simple_expression ';' expression ')' 
                     | DO statement WHILE '(' simple_expression ')' ';'
```

#### WHILE Loop
```c
while (x < 10) {
    x++;
}
```

**Action**: Prints `"PARSED: WHILE loop"`

#### FOR Loop
```c
for (int i = 0; i < 10; i++) {
    printf("%d", i);
}
```

**Action**: Prints `"PARSED: FOR loop"`

**for_initialization**:
```yacc
for_initialization : variable_dec      // C99: int i = 0
                   | expression ';'    // i = 0
                   | ';'                // Empty init
```

#### DO-WHILE Loop
```c
do {
    x++;
} while (x < 10);
```

**Action**: Prints `"PARSED: DO-WHILE loop"`

---

### 10. Other Statements

#### `return_statement`
```yacc
return_statement : RETURN return_suffix

return_suffix : ';'              // return;
              | expression ';'   // return value;
```

**Examples**:
```c
return;          // Void return
return 42;       // Return value
return x + y;    // Return expression
```

**Action**: Prints `"PARSED: Return statement"`

#### `break_statement`
```yacc
break_statement : BREAK ';'
```

**Action**: Prints `"PARSED: Break statement"`

---

## Expression Grammar

### Expression Hierarchy

The grammar implements **operator precedence** through recursive rule structure and yacc precedence declarations.

```
expression
    ├── simple_expression (logical OR)
    │   └── and_expression (logical AND)
    │       └── unary_relation_expression (NOT)
    │           └── regular_expression (relational operators)
    │               └── sum_expression (addition, subtraction)
    │                   └── term (multiplication, division, modulo)
    │                       └── factor (atoms)
    │                           ├── func (function calls, parentheses, constants)
    │                           └── iden (identifiers, arrays, struct members)
    └── iden expressions (assignments)
```

---

### 11. Expressions

#### `expression`
```yacc
expression : iden expressions        // Assignment expressions
           | simple_expression       // All other expressions
```

#### `expressions` (Assignment Operators)
```yacc
expressions : '=' expression         // x = 5
            | ADD_EQUAL expression   // x += 5
            | SUBTRACT_EQUAL expr    // x -= 5
            | MULTIPLY_EQUAL expr    // x *= 5
            | DIVIDE_EQUAL expr      // x /= 5
            | MOD_EQUAL expr         // x %= 5
            | INCREMENT              // x++
            | DECREMENT              // x--
```

**Precedence** (Right-associative):
```yacc
%right MOD_EQUAL
%right MULTIPLY_EQUAL DIVIDE_EQUAL
%right ADD_EQUAL SUBTRACT_EQUAL
%right '='
```

**Actions**: Prints assignment type (e.g., `"PARSED: Assignment expression"`)

---

### 12. Logical Expressions

#### `simple_expression` (Logical OR)
```yacc
simple_expression : and_expression simple_expression_breakup

simple_expression_breakup : OR_OR and_expression simple_expression_breakup
                          | /* empty */
```

**Example**: `a || b || c`

#### `and_expression` (Logical AND)
```yacc
and_expression : unary_relation_expression and_expression_breakup

and_expression_breakup : AND_AND unary_relation_expression and_expression_breakup
                       | /* empty */
```

**Example**: `a && b && c`

**Precedence**:
```yacc
%left OR_OR     // Lower precedence
%left AND_AND   // Higher precedence
```

---

### 13. Relational Expressions

#### `unary_relation_expression`
```yacc
unary_relation_expression : NOT unary_relation_expression
                          | regular_expression
```

**Example**: `!flag`, `!(x > 5)`

#### `regular_expression`
```yacc
regular_expression : sum_expression regular_expression_breakup

regular_expression_breakup : relational_operators sum_expression
                           | /* empty */
```

#### `relational_operators`
```yacc
relational_operators : GREAT_EQUAL    // >=
                     | LESS_EQUAL     // <=
                     | GREAT          // >
                     | LESS           // <
                     | EQUAL          // ==
                     | NOT_EQUAL      // !=
```

**Precedence**:
```yacc
%left EQUAL NOT_EQUAL
%left LESS_EQUAL LESS GREAT_EQUAL GREAT
```

**Examples**:
```c
x == y
a < b
x >= 10
y != 0
```

---

### 14. Arithmetic Expressions

#### `sum_expression` (Addition/Subtraction)
```yacc
sum_expression : sum_expression sum_operators term
               | term

sum_operators : '+'
              | '-'
```

**Left-associative**: `a + b + c` → `(a + b) + c`

**Precedence**:
```yacc
%left '+' '-'
```

#### `term` (Multiplication/Division/Modulo)
```yacc
term : term multiply_operators factor
     | factor

multiply_operators : '*'
                   | '/'
                   | '%'
```

**Left-associative**: `a * b * c` → `(a * b) * c`

**Precedence**:
```yacc
%left '*' '/' '%'    // Higher than + -
```

**Precedence Table**:
```
Highest:  *  /  %
          +  -
          <  >  <=  >=
          ==  !=
          &&
Lowest:   ||
```

---

### 15. Primary Expressions

#### `factor`
```yacc
factor : func
       | iden
```

Atoms of expressions: constants, identifiers, function calls, parenthesized expressions.

#### `func`
```yacc
func : '(' expression ')'        // Parenthesized expression
     | func_call                  // Function call
     | constant                   // Literal constant
```

**Examples**:
```c
(x + y)         // Parenthesized
foo(a, b)       // Function call
42              // Integer constant
3.14            // Float constant
'a'             // Character constant
"hello"         // String constant
```

#### `func_call`
```yacc
func_call : identifier '(' arguments ')'

arguments : arguments_list
          | /* empty */

arguments_list : expression extended_arguments

extended_arguments : ',' expression extended_arguments
                   | /* empty */
```

**Supports**:
```c
func()              // No arguments
func(x)             // One argument
func(x, y, z)       // Multiple arguments
func(a + b, foo())  // Expression arguments
```

**Action**: Prints `"PARSED: Function call to 'NAME'"`

---

### 16. Identifiers and Access

#### `iden`
```yacc
iden : identifier
     | iden extended_iden

extended_iden : '[' expression ']'    // Array access
              | '.' identifier        // Struct member access
```

**Supported Access Patterns**:
```c
x               // Simple variable
arr[5]          // Array indexing
arr[i+1]        // Expression index
point.x         // Struct member
matrix[i][j]    // Multi-dimensional array
node.next.data  // Chained member access
```

---

### 17. Constants

#### `constant`
```yacc
constant : integer_constant      // 42, -10, 0xFF
         | string_constant       // "hello"
         | float_constant        // 3.14, 1.0e-5
         | character_constant    // 'a', '\n'
```

**Actions**:
- `insert_value()`: Stores constant in constant table
- Prints constant type and value
- Records line number in constant table

**Examples**:
```c
int x = 42;              // Integer constant
float pi = 3.14159;      // Float constant
char ch = 'A';           // Character constant
char str[] = "Hello";    // String constant
```

---

## Operator Precedence Summary

### Precedence Table (High to Low)

| Level | Operators | Associativity | Description |
|-------|-----------|---------------|-------------|
| 1 | `++` `--` | Left | Postfix increment/decrement |
| 2 | `!` `sizeof` | Right | Unary operators |
| 3 | `*` `/` `%` | Left | Multiplicative |
| 4 | `+` `-` | Left | Additive |
| 5 | `<` `>` `<=` `>=` | Left | Relational |
| 6 | `==` `!=` | Left | Equality |
| 7 | `^` | Left | Bitwise XOR |
| 8 | `&&` | Left | Logical AND |
| 9 | `\|\|` | Left | Logical OR |
| 10 | `=` `+=` `-=` `*=` `/=` `%=` | Right | Assignment |

### Associativity Rules

**Left-associative** (evaluated left-to-right):
```c
a + b + c    →  (a + b) + c
a * b * c    →  (a * b) * c
a && b && c  →  (a && b) && c
```

**Right-associative** (evaluated right-to-left):
```c
a = b = c       →  a = (b = c)
a += b += c     →  a += (b += c)
```

---

## Symbol and Constant Tables

### Symbol Table

**Stores**:
- Variable names
- Function names
- Struct names

**Information Tracked**:
- **Name**: Identifier string
- **Type**: Data type (int, float, struct, etc.)
- **Class**: Variable, Function, Struct
- **Value**: Initial value (if assigned)
- **Dimensions**: Array sizes
- **Parameters**: Function parameter list
- **Line Numbers**: All lines where symbol appears

**Functions**:
```c
void insert_type();           // Associates type with identifier
void insert_value();          // Stores initial value
void insert_dimensions();     // Stores array dimensions
void insert_parameters();     // Stores function parameters
```

### Constant Table

**Stores**:
- Integer constants
- Float constants
- String constants
- Character constants

**Information Tracked**:
- **Value**: Constant value
- **Type**: INT/FLOAT/STRING/CHAR
- **Line Number**: Where constant appears

**Function**:
```c
void insert_const_table(char* name, char* type);
```

---

## Parser States

The parser generates **hundreds of states** during LR parsing. Key state types:

### Initial States
- **State 0**: Start state, expects declarations
- **State 1-10**: Recognizing data types and keywords

### Expression States
- **State 72**: **CONFLICT STATE** - Function call vs identifier
  - Shift on `(` to recognize function call
  - Reduce to complete identifier

### Statement States
- **State 216**: **CONFLICT STATE** - Dangling else
  - Shift on `ELSE` to bind to nearest if
  - Reduce to complete if without else

### Final States
- **Accept State**: Successfully parsed complete program
- **Error States**: Syntax errors detected

---

## Error Handling

### `yyerror` Function
```c
void yyerror(char *s) {
    printf("Line No. : %d %s %s\n", yylineno, s, yytext);
    flag = 1;
}
```

**On Error**:
1. Reports line number
2. Prints error message
3. Shows problematic token (`yytext`)
4. Sets error flag
5. **Still prints symbol and constant tables**
6. Outputs `"INVALID PARSE"`

### Error Recovery

Basic error recovery is built into yacc. The parser:
- Attempts to recover from errors
- Continues parsing to find more errors
- Reports all syntax errors found

---

## Output Format

### During Parsing
```
========== PARSING OUTPUT ==========

PARSED: Variable declaration of type 'int'
PARSED: Identifier 'x' with type 'int'
PARSED: Integer constant 5
PARSED: Assignment expression
PARSED: Function 'main' with type 'int'
...

========== PARSING COMPLETE ==========
```

### Symbol Table
```
                              SYMBOL TABLE
                              ------------
+------------+--------------------+------------+------------+------------+------------+------------+
| SYMBOL     | CLASS              | TYPE       | VALUE      | DIMENSIONS | PARAMETERS | LINE NO    |
+------------+--------------------+------------+------------+------------+------------+------------+
| x          | Variable           | int        | 5          |            |            | 3,5,7      |
| main       | Function           | int        |            |            |            | 10         |
+------------+--------------------+------------+------------+------------+------------+------------+
```

### Constant Table
```
                              CONSTANT TABLE
                              --------------
CONSTANT             | TYPE                 | LINE NO   
--------------------------------------------------------
5                    | int                  | 3
3.14                 | float                | 7
"hello"              | string               | 12
```

### Final Status
```
VALID PARSE
```
or
```
INVALID PARSE
```

---

## Usage

### Compile Parser
```bash
yacc -d yacc_code.y
lex lex_code.l
gcc lex.yy.c y.tab.c lib/table.c -o parser
```

### Run Parser
```bash
./parser < input.c
```

### View Detailed State Information
```bash
yacc -d -v yacc_code.y
cat y.output    # Shows all states and conflicts
```

---

## Grammar Statistics

- **Grammar Rules**: ~80 production rules
- **Terminal Symbols**: ~40 tokens
- **Non-terminal Symbols**: ~50 non-terminals
- **States**: ~300+ LR states (check y.output)
- **Conflicts**: 2 shift/reduce (expected and correct)
- **Reduce/Reduce Conflicts**: 0 (grammar is unambiguous)

---

## Supported C Features

### ✓ Supported
- Variable declarations (all basic types)
- Arrays (single and multi-dimensional)
- Structures (definition and usage)
- Functions (with parameters)
- Expressions (arithmetic, logical, relational)
- Assignment operators (=, +=, -=, *=, /=, %=)
- Increment/decrement (++, --)
- Control flow (if, if-else, nested if)
- Loops (while, for, do-while)
- Return statements
- Break statements
- Function calls
- Array indexing
- Struct member access

### ✗ Not Supported (Future Extensions)
- Pointers (*, &, ->)
- Switch-case statements
- Continue, goto
- Typedefs
- Enums, unions
- Preprocessor directives
- Multiple file compilation
- Function prototypes vs definitions

---

## References

- **Yacc Manual**: AT&T Yacc Documentation
- **Lex & Yacc**: O'Reilly book by Levine, Mason, Brown
- **Compilers**: Dragon Book by Aho, Sethi, Ullman
- **C Standard**: ISO/IEC 9899 (C Language Specification)

---

## Conclusion

This grammar provides a **robust foundation for parsing C programs**, handling:
- ✓ Complex expressions with proper precedence
- ✓ Nested control structures
- ✓ Function definitions and calls
- ✓ Arrays and structures
- ✓ Symbol and constant tracking
- ✓ Meaningful error messages

The 2 shift/reduce conflicts are **expected, documented, and correctly resolved** by yacc's default behavior.

