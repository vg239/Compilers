lex lex_code.l
yacc -d yacc_code.y

gcc lex.yy.c y.tab.c lib/table.c

# Create tests_outputs directory if it doesn't exist
mkdir -p tests_outputs

# Run the tests

echo "Running test1.c"
echo "----------------------------------------------------"
./a.out < tests/test1.c > tests_outputs/test1.txt

echo "Running test2.c" 
echo "----------------------------------------------------"
./a.out < tests/test2.c > tests_outputs/test2.txt

echo "Running test3.c"
echo "----------------------------------------------------"
./a.out < tests/test3.c > tests_outputs/test3.txt

echo "Running test4.c"
echo "----------------------------------------------------"
./a.out < tests/test4.c > tests_outputs/test4.txt

echo "Running test5.c"
echo "----------------------------------------------------"
./a.out < tests/test5.c > tests_outputs/test5.txt

echo "Running test7.c"
echo "----------------------------------------------------"
./a.out < tests/test7.c > tests_outputs/test7.txt

echo "Running test8.c"
echo "----------------------------------------------------"
./a.out < tests/test8.c > tests_outputs/test8.txt

echo "Running test9.c"
echo "----------------------------------------------------"
./a.out < tests/test9.c > tests_outputs/test9.txt

echo "Running test10.c"
echo "----------------------------------------------------"
./a.out < tests/test10.c > tests_outputs/test10.txt