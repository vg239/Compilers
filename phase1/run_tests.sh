mkdir -p test_outputs

# Compile the lexical analyzer
flex init.l
gcc lex.yy.c -o lexer

# Check if compilation was successful
if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

# Process each test file
for test_file in tests/test*.c; do
    echo "Processing $test_file..."
    
    test_num=$(echo $test_file | grep -o '[0-9]\+')
    output_file="test_outputs/test${test_num}_output.txt"
    
    # Run the lexer and save output
    ./lexer "$test_file" > "$output_file" 2>&1
    
    echo "Output saved to $output_file"
done

echo "Testing complete! Results are in the test_outputs directory"
