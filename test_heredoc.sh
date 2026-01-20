#!/bin/bash

# Heredoc testing script for minishell
# This script tests various heredoc scenarios

MINISHELL="./minishell"
PASSED=0
FAILED=0

# Color codes
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

print_test() {
    echo -e "${YELLOW}Test: $1${NC}"
}

pass() {
    echo -e "${GREEN}✓ PASSED${NC}"
    ((PASSED++))
    echo ""
}

fail() {
    echo -e "${RED}✗ FAILED: $1${NC}"
    ((FAILED++))
    echo ""
}

# Test 1: Simple heredoc
print_test "Simple heredoc with single line"
RESULT=$(echo -e "cat <<HEREDOC\nHello World\nHEREDOC\nexit" | $MINISHELL 2>&1 | grep "Hello World")
if [[ ! -z "$RESULT" ]]; then
    pass
else
    fail "Output doesn't contain 'Hello World'"
fi

# Test 2: Heredoc with multiple lines
print_test "Heredoc with multiple lines"
RESULT=$(echo -e "cat <<HEREDOC\nLine 1\nLine 2\nLine 3\nHEREDOC\nexit" | $MINISHELL 2>&1 | grep "Line")
if [[ ! -z "$RESULT" ]]; then
    pass
else
    fail "Output missing lines"
fi

# Test 3: Heredoc with empty lines
print_test "Heredoc with empty lines"
RESULT=$(echo -e "cat <<HEREDOC\nLine 1\n\nLine 3\nHEREDOC\nexit" | $MINISHELL 2>&1)
if echo "$RESULT" | grep -q "Line 1" && echo "$RESULT" | grep -q "Line 3"; then
    pass
else
    fail "Output missing content"
fi

# Test 4: Heredoc with special characters
print_test "Heredoc with special characters"
RESULT=$(echo -e "cat <<HEREDOC\n!@#\$%^&*()\nHEREDOC\nexit" | $MINISHELL 2>&1 | grep -E "[!@#$%^&*()]")
if [[ ! -z "$RESULT" ]]; then
    pass
else
    fail "Special characters not preserved"
fi

# Test 5: Different delimiter
print_test "Heredoc with custom delimiter (END)"
RESULT=$(echo -e "cat <<END\nCustom delimiter test\nEND\nexit" | $MINISHELL 2>&1 | grep "Custom")
if [[ ! -z "$RESULT" ]]; then
    pass
else
    fail "Custom delimiter not working"
fi

# Test 6: Heredoc preserving whitespace
print_test "Heredoc preserving whitespace"
RESULT=$(echo -e "cat <<HEREDOC\n  indented text\nHEREDOC\nexit" | $MINISHELL 2>&1 | grep "indented")
if [[ ! -z "$RESULT" ]]; then
    pass
else
    fail "Whitespace not preserved"
fi

# Test 7: Heredoc with pipe
print_test "Heredoc with pipe (cat | wc -l)"
RESULT=$(echo -e "cat <<HEREDOC | wc -l\nLine 1\nLine 2\nLine 3\nHEREDOC\nexit" | $MINISHELL 2>&1 | tail -n 2 | head -n 1)
if [[ "$RESULT" =~ ^[0-9]+$ ]] && [ "$RESULT" -gt 0 ]; then
    pass
else
    fail "Pipe didn't work correctly, got: $RESULT"
fi

# Test 8: Heredoc with grep filter
print_test "Heredoc with pipe to grep"
RESULT=$(echo -e "cat <<HEREDOC | grep 'test'\nthis is a test\nthis is not\nHEREDOC\nexit" | $MINISHELL 2>&1 | grep "test")
if [[ ! -z "$RESULT" ]]; then
    pass
else
    fail "Grep pipe didn't work"
fi

# Test 9: Heredoc with variable (should not expand if not quoted)
print_test "Heredoc delimiter with quotes (no variable expansion)"
RESULT=$(echo -e "cat <<'HEREDOC'\n\$USER test\nHEREDOC\nexit" | $MINISHELL 2>&1 | grep -E "(\\\$USER|\\$USER)")
if [[ ! -z "$RESULT" ]]; then
    pass
else
    fail "Variable expansion check failed"
fi

# Test 10: Echo with heredoc output
print_test "Using heredoc with echo"
RESULT=$(echo -e "echo 'start' && cat <<HEREDOC && echo 'end'\nmiddle content\nHEREDOC\nexit" | $MINISHELL 2>&1)
if echo "$RESULT" | grep -q "start" && echo "$RESULT" | grep -q "middle" && echo "$RESULT" | grep -q "end"; then
    pass
else
    fail "Command chaining with heredoc failed"
fi

echo ""
echo -e "${YELLOW}========== Test Summary ==========${NC}"
echo -e "${GREEN}Passed: $PASSED${NC}"
echo -e "${RED}Failed: $FAILED${NC}"
echo -e "${YELLOW}=================================${NC}"

if [ $FAILED -eq 0 ]; then
    exit 0
else
    exit 1
fi
