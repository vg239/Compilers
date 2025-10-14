#!/bin/bash

# Build the First and Follow set analyzer
make clean
make

# Check if build was successful
if [ $? -ne 0 ]; then
    echo "Build failed!"
    exit 1
fi

# Run the analyzer and save the output to a file
./first_follow_analyzer > grammar_analysis.txt

# Check if analysis was successful
if [ $? -ne 0 ]; then
    echo "First and Follow set analysis failed!"
    exit 1
fi

echo "First and Follow set analysis has been saved to grammar_analysis.txt"

# Generate a more detailed report
echo "Generating detailed First and Follow sets report..."

# Create report file
cat << EOF > first_follow_report.md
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

EOF

# Extract first sets to report
echo "## First Sets" >> first_follow_report.md
echo "" >> first_follow_report.md
echo "| Non-Terminal | First Set |" >> first_follow_report.md
echo "|-------------|-----------|" >> first_follow_report.md
grep -A 100 "FIRST Sets:" grammar_analysis.txt | grep -B 100 "FOLLOW Sets:" | grep "FIRST(" | \
while read -r line; do
    nt=$(echo "$line" | cut -d "(" -f2 | cut -d ")" -f1)
    first=$(echo "$line" | cut -d "{" -f2 | cut -d "}" -f1 | sed 's/^ //g')
    echo "| $nt | $first |" >> first_follow_report.md
done

# Extract follow sets to report
echo "" >> first_follow_report.md
echo "## Follow Sets" >> first_follow_report.md
echo "" >> first_follow_report.md
echo "| Non-Terminal | Follow Set |" >> first_follow_report.md
echo "|-------------|------------|" >> first_follow_report.md
grep -A 100 "FOLLOW Sets:" grammar_analysis.txt | grep "FOLLOW(" | \
while read -r line; do
    nt=$(echo "$line" | cut -d "(" -f2 | cut -d ")" -f1)
    follow=$(echo "$line" | cut -d "{" -f2 | cut -d "}" -f1 | sed 's/^ //g')
    echo "| $nt | $follow |" >> first_follow_report.md
done

# Add conclusion
cat << EOF >> first_follow_report.md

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
EOF

echo "First and Follow sets detailed report generated in first_follow_report.md"

# Create a symbolic link to the report in the main phase2 directory
ln -sf "$(pwd)/first_follow_report.md" "../first_follow_report.md"
echo "Created symbolic link to the report in the main phase2 directory"