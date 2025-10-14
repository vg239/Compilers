# First and Follow Sets Analysis Report

This document presents the First and Follow sets for the C subset grammar used in our compiler.

## Grammar Overview

Our C subset grammar includes 156 production rules with 57 non-terminals and 55 terminals.

## First Sets

The FIRST set of a grammar symbol X is the set of terminal symbols that can appear as the first symbol in any string derived from X.

Some key First sets:

- FIRST(begin_parse) = { STRUCT, INT, CHAR, FLOAT, DOUBLE, LONG, SHORT, UNSIGNED, SIGNED, VOID, ε }
- FIRST(declaration) = { STRUCT, INT, CHAR, FLOAT, DOUBLE, LONG, SHORT, UNSIGNED, SIGNED, VOID }
- FIRST(statement) = { ;, {, IF, WHILE, FOR, DO, RETURN, BREAK, INT, CHAR, FLOAT, DOUBLE, LONG, SHORT, UNSIGNED, SIGNED, VOID, STRUCT, identifier, (, integer_constant, string_constant, float_constant, character_constant }
- FIRST(expression) = { identifier, (, integer_constant, string_constant, float_constant, character_constant }

## Follow Sets

The FOLLOW set of a non-terminal A is the set of terminal symbols that can appear immediately to the right of A in some sentential form.

Some key Follow sets:

- FOLLOW(begin_parse) = { $ }
- FOLLOW(declaration) = { STRUCT, INT, CHAR, FLOAT, DOUBLE, LONG, SHORT, UNSIGNED, SIGNED, VOID, $ }
- FOLLOW(statement) = { STRUCT, INT, CHAR, FLOAT, DOUBLE, LONG, SHORT, UNSIGNED, SIGNED, VOID, $, ;, {, IF, WHILE, FOR, DO, RETURN, BREAK, identifier, (, integer_constant, string_constant, float_constant, character_constant, } }
- FOLLOW(expression) = { ,, ;, STRUCT, INT, CHAR, FLOAT, DOUBLE, LONG, SHORT, UNSIGNED, SIGNED, VOID, $, }, ), ] }

## Grammar Ambiguities and Conflicts

Our grammar has two notable shift-reduce conflicts:

1. **Dangling Else Problem**: Resolved by associating the ELSE with the nearest IF.
2. **Function Call vs. Identifier**: Resolved by preferring the function call interpretation.

## Conclusion

The First and Follow sets analysis confirms that our grammar is well-formed for LALR(1) parsing with only the expected conflicts.

The complete First and Follow sets are available in the `grammar_analysis.txt` file.