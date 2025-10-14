# C Subset Compiler Requirements

This document outlines the requirements for the C subset compiler and their implementation status.

## Core Requirements

### Lexical Analysis (Phase 1)

| Requirement | Status | Implementation Details |
|-------------|--------|------------------------|
| Tokenize C subset code | ✓ Implemented | Uses Flex to define patterns and actions for all tokens |
| Identify keywords | ✓ Implemented | Recognizes all C keywords like `int`, `if`, `while`, etc. |
| Recognize identifiers | ✓ Implemented | Pattern: `[a-zA-Z_][a-zA-Z0-9_]*` |
| Parse numeric constants | ✓ Implemented | Handles both integer and floating-point constants |
| Handle string literals | ✓ Implemented | Supports escape sequences within strings |
| Process character constants | ✓ Implemented | Includes single characters and escape sequences |
| Detect comments | ✓ Implemented | Both single-line (`//`) and multi-line (`/* */`) comments |
| Maintain symbol table | ✓ Implemented | Hash table with chaining for collision resolution |
| Maintain constant table | ✓ Implemented | Stores all literal values with their types |
| Track line numbers | ✓ Implemented | Records line numbers for all tokens |
| Error detection | ✓ Implemented | Detects unmatched comments, malformed numbers, etc. |

### Syntax Analysis (Phase 2)

| Requirement | Status | Implementation Details |
|-------------|--------|------------------------|
| Define C subset grammar | ✓ Implemented | Complete grammar in `yacc_code.y` |
| Build LALR(1) parser | ✓ Implemented | Uses Yacc/Bison to generate parser tables |
| Handle variable declarations | ✓ Implemented | All C data types with modifiers |
| Process function declarations | ✓ Implemented | With parameter lists and return types |
| Support structure definitions | ✓ Implemented | With member declarations |
| Parse control structures | ✓ Implemented | `if`, `if-else`, `while`, `for`, `do-while` |
| Implement expression parsing | ✓ Implemented | Full operator precedence and associativity |
| Support array declarations | ✓ Implemented | Single and multi-dimensional arrays |
| Track nesting levels | ✓ Implemented | Maintains scope information in symbol table |
| Error reporting | ✓ Implemented | Line numbers and context for syntax errors |
| First and Follow sets | ✓ Implemented | Complete analysis in `first_follow_analysis` module |

## Extended Requirements

### Symbol Table Enhancements

| Requirement | Status | Implementation Details |
|-------------|--------|------------------------|
| Track variable types | ✓ Implemented | Stored in `symbol_type` field |
| Record array dimensions | ✓ Implemented | Stored in `array_dimensions` field |
| Store initial values | ✓ Implemented | Stored in `value` field |
| Track function parameters | ✓ Implemented | Stored in `parameters` field |
| Record line occurrences | ✓ Implemented | Stored in `line_number` array |
| Track boundaries list | ✓ Implemented | Stored in `boundaries_list` field |
| Procedure definition flag | ✓ Implemented | Stored in `procedure_definition_flag` field |
| Nesting level tracking | ✓ Implemented | Stored in `nesting_level` field |

### First and Follow Analysis

| Requirement | Status | Implementation Details |
|-------------|--------|------------------------|
| Separate module | ✓ Implemented | Located in `phase2/first_follow_analysis/` |
| Grammar representation | ✓ Implemented | Defined in `grammar.h` and `grammar.c` |
| First set computation | ✓ Implemented | Algorithm in `first_follow.c` |
| Follow set computation | ✓ Implemented | Algorithm in `first_follow.c` |
| C subset grammar definition | ✓ Implemented | Defined in `c_grammar.c` |
| Grammar analysis output | ✓ Implemented | Generated in `grammar_analysis.txt` |
| Conflict documentation | ✓ Implemented | Explained in `grammar_conflicts.md` |

### Testing

| Requirement | Status | Implementation Details |
|-------------|--------|------------------------|
| Basic test cases | ✓ Implemented | `test1.c` through `test6.c` |
| Complex nested scopes | ✓ Implemented | `test7.c` with multiple nesting levels |
| Function parameters | ✓ Implemented | `test8.c` with various function signatures |
| Expression precedence | ✓ Implemented | `test9.c` with complex expressions |
| Error cases | ✓ Implemented | `test10.c` with intentional errors |
| Test automation | ✓ Implemented | `run_tests.sh` script |

### Documentation

| Requirement | Status | Implementation Details |
|-------------|--------|------------------------|
| Workflow documentation | ✓ Implemented | `compiler_workflow.md` |
| Concept explanation | ✓ Implemented | `concepts.md` |
| Grammar documentation | ✓ Implemented | `phase2/README.md` and `grammar_conflicts.md` |
| Requirements tracking | ✓ Implemented | This document (`requirements.md`) |
| First/Follow documentation | ✓ Implemented | `first_follow_analysis/README.md` |

## Grammar Conflicts

The grammar has two shift-reduce conflicts that are documented and handled:

1. **Dangling Else Problem**: The ambiguity of which `if` an `else` belongs to in nested if statements is resolved by associating the `else` with the nearest `if`. This is a standard resolution in many programming languages.

2. **Function Call vs. Identifier**: Ambiguity when an identifier is followed by a parenthesis is resolved by preferring the function call interpretation when appropriate.

These conflicts are documented in detail in the `grammar_conflicts.md` file and are handled using Yacc's conflict resolution mechanisms.

## Limitations

The following features of C are not implemented in this subset:

- Pointers and address operations
- Switch-case statements
- Continue statements
- Typedefs
- Enumerations and unions
- Preprocessor directives
- Distinction between function prototypes and definitions

These limitations are intentional to keep the project scope manageable while still implementing a useful subset of the C language.