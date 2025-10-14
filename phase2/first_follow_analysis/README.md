# First and Follow Sets Analysis

This module analyzes the C subset grammar used in the compiler and computes the First and Follow sets for all non-terminals.

## Purpose

First and Follow sets are essential in compiler construction for:

1. **Predictive parsing**: Determining which production rule to apply
2. **Error recovery**: Identifying synchronization points
3. **Grammar validation**: Detecting ambiguities and conflicts

## Files

- **grammar.h/grammar.c**: Core data structures and functions for representing and manipulating grammars
- **first_follow.c**: Algorithms for computing First and Follow sets
- **c_grammar.c**: Implementation of our C subset grammar
- **Makefile**: Build instructions
- **run_analysis.sh**: Script to run the analysis and generate reports
- **grammar_conflicts.md**: Documentation of grammar conflicts and their resolution

## Usage

To run the First and Follow set analysis:

```bash
cd phase2/first_follow_analysis
chmod +x run_analysis.sh
./run_analysis.sh
```

This will:
1. Build the analyzer
2. Compute First and Follow sets
3. Generate `grammar_analysis.txt` with raw output
4. Create `first_follow_report.md` with formatted tables and explanations
5. Create a symbolic link to the report in the main phase2 directory

## Integration with Main Compiler

The First and Follow set analysis is a separate module that analyzes the grammar used by the main compiler. While it doesn't directly modify the compiler's parsing behavior, it provides valuable insights into the grammar's structure.

### How It Relates to the Parser

1. **Grammar Consistency**: The grammar defined in `c_grammar.c` must match the one in `yacc_code.y`
2. **Conflict Analysis**: The analyzer helps explain the shift-reduce conflicts in the parser
3. **Documentation**: The reports generated serve as documentation for the grammar

## Algorithm Details

### First Set Computation

1. For each terminal `a`, FIRST(a) = {a}
2. For each non-terminal A, if A → ε is a production, add ε to FIRST(A)
3. For each production A → X₁X₂...Xₙ:
   - Add FIRST(X₁) - {ε} to FIRST(A)
   - If ε ∈ FIRST(X₁), add FIRST(X₂) - {ε} to FIRST(A)
   - If ε ∈ FIRST(X₁) and ε ∈ FIRST(X₂), add FIRST(X₃) - {ε} to FIRST(A)
   - Continue this process
   - If ε ∈ FIRST(Xᵢ) for all i from 1 to n, add ε to FIRST(A)

### Follow Set Computation

1. Add $ (end marker) to FOLLOW(S), where S is the start symbol
2. For each production A → αBβ, add FIRST(β) - {ε} to FOLLOW(B)
3. For each production A → αB or A → αBβ where ε ∈ FIRST(β), add FOLLOW(A) to FOLLOW(B)
4. Repeat steps 2-3 until no more changes are made to any FOLLOW set

## Extending the Analysis

To modify the grammar:

1. Edit `c_grammar.c` to add/remove/modify productions
2. Run `./run_analysis.sh` to generate updated First and Follow sets
3. Check for any new conflicts or issues in the output
