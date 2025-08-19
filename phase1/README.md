# Phase 1

## Overview

A lexical analyzer for C language built with LEX/Flex. Recognizes tokens, detects errors, and maintains symbol/constant tables.

## Files

```
phase1/
├── init.l              # Flex lexer source
├── run_tests.sh        # Test automation script
├── tests/             # Test files (test1.c - test10.c)
├── test_outputs/      # Test results
└── README.md
```

## What It Recognizes

**Tokens:**
- Keywords: `int`, `float`, `if`, `while`, etc.
- Identifiers: variable and function names
- Constants: numbers, strings, characters
- Operators: `+`, `-`, `==`, `&&`, etc.
- Symbols: `(`, `)`, `{`, `}`, `;`, `,`
- Preprocessor: `#include`, `#define`

**Comments:**
- Single line: `//`
- Multi-line: `/* */`

**Error Detection:**
- Invalid tokens (reports line numbers)
- Unmatched comments
- Incomplete strings
- Invalid numbers (multiple dots)
- Invalid identifiers (with @ symbol)

## Tables

**Symbol Table:**
| Name | Type | Dimensions | Frequency | Return Type | Parameters |
|------|------|------------|-----------|-------------|------------|
| Token | Type | - | Count | - | - |

**Constant Table:**
| Variable Name | Line Number | Value | Type |
|---------------|-------------|-------|------|
| Constant | Line | Value | Type |

## Token Values

| Token | Value | Examples |
|-------|-------|----------|
| Keywords | 1-32 | `int`, `if`, `while` |
| Identifiers | 33 | `main`, `count` |
| Comments | 34-36 | `//`, `/*`, `*/` |
| Operators | 37-52 | `+`, `==`, `&&` |
| Symbols | 53-54, 63-69 | `;`, `(`, `{`, `[` |
| Preprocessor | 55-56 | `#include`, `#define` |
| Numbers | 60-61 | `123`, `3.14` |
| Characters | 73 | `'a'`, `'9'` |
| Strings | 75 | `"hello"` |

**Error Tokens:**
- 71: Invalid numbers (e.g., `123.45.67`)
- 72: Invalid identifiers (e.g., `var@name`)

## Usage

**Install dependencies:**
```bash
sudo apt-get install flex gcc
```

**Run tests:**
```bash
chmod +x run_tests.sh
./run_tests.sh
```

**Manual usage:**
```bash
flex init.l
gcc lex.yy.c -o lexer
./lexer tests/test1.c
```

## Test Files

- `test1.c` - `test10.c`: Various C code samples
- Tests cover keywords, operators, strings, errors, etc.
- Results saved in `test_outputs/` directory

## Output Examples

**Token identification:**
```
Line 5: Token 'int' identified as KEYWORD
Line 6: Token '{' identified as SPECIAL_SYMBOL
```

**Error messages:**
```
ERROR!! INCOMPLETE STRING at Line 12
ERROR!! UNKNOWN TOKEN WITH "@" at Line 18
```

**Tables:**
```
SYMBOL TABLE
SNo | Name | Type     | Frequency
1   | int  | KEYWORD  | 3
2   | main | IDENTIFIER | 1

CONSTANT TABLE  
SNo | Variable Name | Line Number | Type
1   | 100          | 8           | INTEGER CONSTANT
```
