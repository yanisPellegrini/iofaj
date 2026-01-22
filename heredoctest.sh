#!/bin/bash

# Minishell Heredoc Test Script
# Run with: bash heredoc_test.sh

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

PASS=0
FAIL=0

echo "======================================"
echo "   MINISHELL HEREDOC TESTS"
echo "======================================"
echo ""

# Test 1: Basic heredoc
echo -n "Test 1: Basic heredoc... "
result=$(cat << EOF
hello world
EOF
)
if [ "$result" = "hello world" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 2: Multiple lines
echo -n "Test 2: Multiple lines... "
result=$(cat << EOF
line one
line two
line three
EOF
)
expected="line one
line two
line three"
if [ "$result" = "$expected" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC}"
    ((FAIL++))
fi

# Test 3: Variable expansion
echo -n "Test 3: Variable expansion (\$USER)... "
result=$(cat << EOF
Hello $USER
EOF
)
expected="Hello $USER"
if [ "$result" = "$expected" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result', expected: '$expected'"
    ((FAIL++))
fi

# Test 4: Exit code expansion
echo -n "Test 4: Exit code expansion (\$?)... "
true  # Set exit code to 0
result=$(cat << EOF
Exit: $?
EOF
)
if [ "$result" = "Exit: 0" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 5: Single quoted delimiter - no expansion
echo -n "Test 5: Single quoted delimiter (no expansion)... "
result=$(cat << 'EOF'
Hello $USER
EOF
)
if [ "$result" = 'Hello $USER' ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result', expected: 'Hello \$USER'"
    ((FAIL++))
fi

# Test 6: Double quoted delimiter - no expansion
echo -n "Test 6: Double quoted delimiter (no expansion)... "
result=$(cat << "EOF"
Hello $USER
EOF
)
if [ "$result" = 'Hello $USER' ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result', expected: 'Hello \$USER'"
    ((FAIL++))
fi

# Test 7: Empty heredoc
echo -n "Test 7: Empty heredoc... "
result=$(cat << EOF
EOF
)
if [ -z "$result" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result', expected empty"
    ((FAIL++))
fi

# Test 8: Undefined variable
echo -n "Test 8: Undefined variable... "
unset UNDEFINED_VAR_XYZ_123
result=$(cat << EOF
Value:$UNDEFINED_VAR_XYZ_123:end
EOF
)
if [ "$result" = "Value::end" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 9: Custom variable
echo -n "Test 9: Custom variable expansion... "
export MYTEST="works"
result=$(cat << EOF
Test $MYTEST here
EOF
)
if [ "$result" = "Test works here" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 10: Heredoc with pipe
echo -n "Test 10: Heredoc with pipe... "
result=$(cat << EOF | wc -l
line1
line2
line3
EOF
)
result=$(echo $result | tr -d ' ')
if [ "$result" = "3" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 11: Heredoc to file
echo -n "Test 11: Heredoc to file... "
cat << EOF > /tmp/heredoc_test_output.txt
file content
EOF
result=$(cat /tmp/heredoc_test_output.txt)
rm -f /tmp/heredoc_test_output.txt
if [ "$result" = "file content" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 12: Preserve whitespace
echo -n "Test 12: Preserve leading whitespace... "
result=$(cat << EOF
    indented
EOF
)
if [ "$result" = "    indented" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 13: Special characters (not operators)
echo -n "Test 13: Special characters preserved... "
result=$(cat << EOF
chars: @ # % ^ & * ( ) _ + = [ ] { }
EOF
)
expected="chars: @ # % ^ & * ( ) _ + = [ ] { }"
if [ "$result" = "$expected" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC}"
    ((FAIL++))
fi

# Test 14: Dollar sign at end of line
echo -n "Test 14: Dollar sign alone... "
result=$(cat << EOF
cost is 5$
EOF
)
if [ "$result" = "cost is 5\$" ] || [ "$result" = 'cost is 5$' ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

# Test 15: Numeric delimiter
echo -n "Test 15: Numeric delimiter... "
result=$(cat << 123
numbers work
123
)
if [ "$result" = "numbers work" ]; then
    echo -e "${GREEN}PASS${NC}"
    ((PASS++))
else
    echo -e "${RED}FAIL${NC} - got: '$result'"
    ((FAIL++))
fi

echo ""
echo "======================================"
echo -e "Results: ${GREEN}$PASS passed${NC}, ${RED}$FAIL failed${NC}"
echo "======================================"
echo ""

echo -e "${YELLOW}MANUAL TESTS (run these yourself in minishell):${NC}"
echo ""
echo "1. Ctrl+C test:"
echo "   cat << EOF"
echo "   (type something, then press Ctrl+C)"
echo "   Expected: returns to prompt, \$? = 130"
echo ""
echo "2. Ctrl+D test (EOF without delimiter):"
echo "   cat << EOF"
echo "   some text"
echo "   (press Ctrl+D without typing EOF)"
echo "   Expected: warning message, outputs 'some text'"
echo ""
echo "3. Temp file cleanup:"
echo "   ls /tmp/heredoc_* 2>/dev/null; cat << E"
echo "   test"
echo "   E"
echo "   ls /tmp/heredoc_* 2>/dev/null"
echo "   Expected: no heredoc files remain after command"
echo ""

exit $FAIL
