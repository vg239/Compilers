# Grammar Conflicts in the C Subset Parser

This document explains the two shift-reduce conflicts in our LALR(1) parser and why they're harmless.

## Conflict 1: The Dangling Else Problem

### The Conflict

The first shift-reduce conflict occurs with the following grammar rules:

```
conditional_statements → IF '(' simple_expression ')' statement extended_conditional_statements
extended_conditional_statements → ELSE statement | ε
```

This creates an ambiguity known as the "dangling else" problem. When the parser encounters code like:

```c
if (condition1)
    if (condition2)
        statement1;
else
    statement2;
```

The parser cannot determine whether to associate the `else` with the nearest `if (condition2)` or the outer `if (condition1)`.

### Resolution

We resolve this ambiguity using operator precedence directives in Yacc:

```yacc
%nonassoc IF
%nonassoc ELSE
```

This tells Yacc to resolve the conflict by associating the `else` with the nearest (innermost) `if` statement, which is the standard behavior in C. When the parser is at the conflict point, it will shift (continue reading) rather than reduce, making the `else` attach to the most recent `if`.

### Why It's Harmless

This conflict is harmless because:

1. The resolution (associating `else` with the nearest `if`) matches the expected C semantics
2. The conflict is explicitly documented in the grammar with precedence declarations
3. The parser generates the correct parse tree in all cases
4. This is a well-known and expected conflict in LR parsers for C-like languages

## Conflict 2: Function Call vs. Expression

### The Conflict

The second shift-reduce conflict occurs with rules related to function calls and expressions:

```
factor → func | iden
func → '(' expression ')' | func_call | constant
func_call → identifier '(' arguments ')'
```

When the parser sees `identifier(`, it doesn't immediately know if this is:
1. A function call (`func_call`)
2. An identifier followed by a parenthesized expression

### Resolution

The parser resolves this conflict by preferring the shift action, which correctly interprets `identifier(` as the beginning of a function call rather than an identifier followed by a parenthesized expression.

### Why It's Harmless

This conflict is harmless because:

1. The shift action (treating it as a function call) is the correct interpretation in C
2. The grammar is designed to ensure that both interpretations would ultimately produce the same abstract syntax tree
3. The parser will always parse function calls correctly with this resolution
4. This is consistent with C language semantics where ambiguities are resolved in favor of function calls

## Verification of No Reduce-Reduce Conflicts

Our grammar has been carefully designed to avoid reduce-reduce conflicts, which are more serious than shift-reduce conflicts. Reduce-reduce conflicts occur when the parser has two different grammar rules that could be applied to the same input.

We've verified that our grammar contains:
- 2 shift-reduce conflicts (explained above)
- 0 reduce-reduce conflicts

This confirms that our grammar is well-structured and will produce deterministic and correct parses for valid C subset code.

## Impact on Parser Generation

When Yacc generates the parser, it reports:

```
%expect 2
```

This directive tells Yacc to expect exactly 2 shift-reduce conflicts, which helps ensure that no additional conflicts are accidentally introduced during grammar modifications. If the number of conflicts changes, Yacc will issue a warning, alerting us to potential problems.

In the `y.output` file, the conflict states are:
- State 72: Function call vs. identifier conflict
- State 216: Dangling else conflict

The parser resolves both conflicts deterministically according to the rules described above.
